#include "rdt.h"
#include "event_loop.h"
#include "congestion_control.h"
#include "packet.h"
#include "socket_layer.h"
#include "logger.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define MAX_WINDOW_SIZE 64

struct rdt_connection {
    int sockfd;
    rdt_event_loop_t* event_loop;
    rdt_congestion_t cc;
    rdt_stats_t stats;
    rdt_loss_sim_t loss_sim;
    
    // Go-Back-N state
    uint32_t send_base;
    uint32_t next_seq_num;
    rdt_packet_t send_window[MAX_WINDOW_SIZE];
    uint32_t send_timestamps[MAX_WINDOW_SIZE];
    int window_valid[MAX_WINDOW_SIZE];
    
    // File transfer
    FILE* file;
    int file_complete;
    struct sockaddr_in peer_addr;
};

static void on_socket_readable(int fd, rdt_event_type_t events, void* user_data);
static int send_next_packets(rdt_connection_t* conn);
static void handle_ack(rdt_connection_t* conn, const rdt_ack_t* ack);
static void handle_timeout(rdt_connection_t* conn);

rdt_connection_t* rdt_create(int port) {
    rdt_connection_t* conn = malloc(sizeof(rdt_connection_t));
    if (!conn) return NULL;
    
    memset(conn, 0, sizeof(*conn));
    
    conn->sockfd = rdt_socket_create(port);
    if (conn->sockfd < 0) {
        free(conn);
        return NULL;
    }
    
    conn->event_loop = rdt_event_loop_create();
    if (!conn->event_loop) {
        rdt_socket_close(conn->sockfd);
        free(conn);
        return NULL;
    }
    
    rdt_cc_init(&conn->cc);
    rdt_loss_sim_init(&conn->loss_sim, 0.1, 42); // 10% loss
    
    rdt_event_loop_add_fd(conn->event_loop, conn->sockfd, RDT_EVENT_READ, 
                          on_socket_readable, conn);
    
    rdt_log_init("logs/rdt_debug.log");
    rdt_log(RDT_LOG_INFO, "RDT connection created on port %d", port);
    
    return conn;
}

int rdt_send_file(rdt_connection_t* conn, const char* filename, struct sockaddr_in* dest) {
    conn->file = fopen(filename, "rb");
    if (!conn->file) {
        rdt_log(RDT_LOG_ERROR, "Failed to open file: %s", filename);
        return RDT_ERROR;
    }
    
    conn->peer_addr = *dest;
    conn->send_base = 0;
    conn->next_seq_num = 0;
    conn->file_complete = 0;
    
    rdt_log(RDT_LOG_INFO, "Starting file transfer: %s", filename);
    
    // Send initial window
    send_next_packets(conn);
    
    // Event loop with adaptive timeout
    while (!conn->file_complete) {
        uint32_t timeout = rdt_cc_get_timeout(&conn->cc);
        int events = rdt_event_loop_run(conn->event_loop, timeout);
        
        if (events == RDT_TIMEOUT) {
            handle_timeout(conn);
        }
    }
    
    fclose(conn->file);
    rdt_log(RDT_LOG_INFO, "File transfer completed");
    return RDT_SUCCESS;
}

static int send_next_packets(rdt_connection_t* conn) {
    uint32_t window_size = rdt_cc_get_window_size(&conn->cc);
    int packets_sent = 0;
    
    while (conn->next_seq_num < conn->send_base + window_size && !conn->file_complete) {
        uint32_t idx = conn->next_seq_num % MAX_WINDOW_SIZE;
        
        // Read data from file
        uint8_t buffer[RDT_DATA_SIZE];
        size_t bytes_read = fread(buffer, 1, RDT_DATA_SIZE, conn->file);
        
        if (bytes_read == 0) {
            conn->file_complete = 1;
            break;
        }
        
        // Create packet
        rdt_packet_encode(&conn->send_window[idx], conn->next_seq_num, buffer, bytes_read);
        conn->send_timestamps[idx] = rdt_get_timestamp_ms();
        conn->window_valid[idx] = 1;
        
        // Simulate packet loss
        if (!rdt_loss_sim_should_drop(&conn->loss_sim)) {
            rdt_socket_send(conn->sockfd, &conn->send_window[idx], 
                           RDT_HEADER_SIZE + bytes_read, &conn->peer_addr);
            rdt_log(RDT_LOG_DEBUG, "SENT seq=%u len=%zu", conn->next_seq_num, bytes_read);
        } else {
            rdt_log(RDT_LOG_DEBUG, "DROPPED seq=%u (simulated loss)", conn->next_seq_num);
        }
        
        conn->next_seq_num++;
        conn->stats.packets_sent++;
        packets_sent++;
    }
    
    return packets_sent;
}

static void on_socket_readable(int fd, rdt_event_type_t events, void* user_data) {
    rdt_connection_t* conn = (rdt_connection_t*)user_data;
    
    uint8_t buffer[RDT_MAX_PACKET_SIZE];
    struct sockaddr_in src_addr;
    
    int bytes = rdt_socket_recv(fd, buffer, sizeof(buffer), &src_addr);
    if (bytes < RDT_HEADER_SIZE) return;
    
    rdt_ack_t ack;
    memcpy(&ack, buffer, RDT_HEADER_SIZE);
    ack.header.seq_num = ntohl(ack.header.seq_num);
    
    handle_ack(conn, &ack);
}

static void handle_ack(rdt_connection_t* conn, const rdt_ack_t* ack) {
    uint32_t ack_seq = ack->header.seq_num;
    
    if (ack_seq >= conn->send_base) {
        // Calculate RTT
        uint32_t idx = ack_seq % MAX_WINDOW_SIZE;
        if (conn->window_valid[idx]) {
            uint32_t rtt = rdt_time_diff_ms(conn->send_timestamps[idx], rdt_get_timestamp_ms());
            rdt_cc_update_rtt(&conn->cc, rtt);
            rdt_log_rtt(ack_seq, rtt, rdt_cc_get_window_size(&conn->cc));
        }
        
        // Slide window
        conn->send_base = ack_seq + 1;
        rdt_cc_on_ack(&conn->cc);
        
        // Send more packets
        send_next_packets(conn);
        
        rdt_log(RDT_LOG_DEBUG, "ACK seq=%u base=%u", ack_seq, conn->send_base);
    } else {
        // Duplicate ACK
        rdt_cc_on_dup_ack(&conn->cc);
        rdt_log(RDT_LOG_DEBUG, "DupACK seq=%u", ack_seq);
    }
}

static void handle_timeout(rdt_connection_t* conn) {
    rdt_log_retransmission(conn->send_base, "timeout");
    rdt_cc_on_timeout(&conn->cc);
    conn->stats.packets_retransmitted++;
    
    // Retransmit from send_base
    uint32_t window_size = rdt_cc_get_window_size(&conn->cc);
    for (uint32_t i = 0; i < window_size && conn->send_base + i < conn->next_seq_num; i++) {
        uint32_t seq = conn->send_base + i;
        uint32_t idx = seq % MAX_WINDOW_SIZE;
        
        if (conn->window_valid[idx]) {
            rdt_socket_send(conn->sockfd, &conn->send_window[idx], 
                           RDT_HEADER_SIZE + conn->send_window[idx].header.length, 
                           &conn->peer_addr);
            conn->send_timestamps[idx] = rdt_get_timestamp_ms();
        }
    }
}

int rdt_receive_file(rdt_connection_t* conn, const char* output_file) {
    FILE* file = fopen(output_file, "wb");
    if (!file) return RDT_ERROR;
    
    uint32_t expected_seq = 0;
    
    while (1) {
        int events = rdt_event_loop_run(conn->event_loop, 5000); // 5s timeout
        if (events == RDT_TIMEOUT) break;
        
        uint8_t buffer[RDT_MAX_PACKET_SIZE];
        struct sockaddr_in src_addr;
        
        int bytes = rdt_socket_recv(conn->sockfd, buffer, sizeof(buffer), &src_addr);
        if (bytes < RDT_HEADER_SIZE) continue;
        
        rdt_packet_t pkt;
        rdt_packet_decode(buffer, bytes, &pkt);
        
        if (rdt_packet_validate(&pkt) != RDT_SUCCESS) continue;
        
        // Send ACK
        rdt_ack_t ack;
        rdt_ack_encode(&ack, pkt.header.seq_num);
        rdt_socket_send(conn->sockfd, &ack, RDT_HEADER_SIZE, &src_addr);
        
        // Write data if in order
        if (pkt.header.seq_num == expected_seq) {
            fwrite(pkt.data, 1, pkt.header.length, file);
            expected_seq++;
            
            if (pkt.header.length < RDT_DATA_SIZE) break; // Last packet
        }
    }
    
    fclose(file);
    return RDT_SUCCESS;
}

int rdt_get_stats(rdt_connection_t* conn, rdt_stats_t* stats) {
    *stats = conn->stats;
    stats->avg_rtt_ms = conn->cc.estimated_rtt;
    stats->window_size = rdt_cc_get_window_size(&conn->cc);
    return RDT_SUCCESS;
}

void rdt_destroy(rdt_connection_t* conn) {
    if (conn) {
        rdt_event_loop_destroy(conn->event_loop);
        rdt_socket_close(conn->sockfd);
        free(conn);
    }
}