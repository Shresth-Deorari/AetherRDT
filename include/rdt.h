#ifndef RDT_H
#define RDT_H

#include <stdint.h>
#include <sys/socket.h>
#include <netinet/in.h>

typedef struct rdt_connection rdt_connection_t;

// Core API
rdt_connection_t* rdt_create(int port);
int rdt_send_file(rdt_connection_t* conn, const char* filename, struct sockaddr_in* dest);
int rdt_receive_file(rdt_connection_t* conn, const char* output_file);
void rdt_destroy(rdt_connection_t* conn);

// Performance metrics
typedef struct {
    double avg_rtt_ms;
    uint32_t packets_sent;
    uint32_t packets_retransmitted;
    double throughput_mbps;
    uint32_t window_size;
} rdt_stats_t;

int rdt_get_stats(rdt_connection_t* conn, rdt_stats_t* stats);

#endif