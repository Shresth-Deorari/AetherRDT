#include "rdt.h"
#include "utils.h"
#include <stdio.h>
#include <arpa/inet.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s <file> <receiver_ip>\n", argv[0]);
        return 1;
    }
    
    rdt_connection_t* conn = rdt_create(8000);
    if (!conn) {
        printf("Failed to create RDT connection\n");
        return 1;
    }
    
    struct sockaddr_in dest = {0};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(8001);
    inet_pton(AF_INET, argv[2], &dest.sin_addr);
    
    printf("Sending file: %s to %s\n", argv[1], argv[2]);
    
    uint32_t start_time = rdt_get_timestamp_ms();
    int result = rdt_send_file(conn, argv[1], &dest);
    uint32_t end_time = rdt_get_timestamp_ms();
    
    if (result == RDT_SUCCESS) {
        rdt_stats_t stats;
        rdt_get_stats(conn, &stats);
        
        uint32_t transfer_time = end_time - start_time;
        printf("\n=== Transfer Complete ===\n");
        printf("Time: %u ms\n", transfer_time);
        printf("Avg RTT: %.2f ms\n", stats.avg_rtt_ms);
        printf("Packets sent: %u\n", stats.packets_sent);
        printf("Retransmissions: %u\n", stats.packets_retransmitted);
        printf("Final window size: %u\n", stats.window_size);
        printf("Retransmission rate: %.2f%%\n", 
               100.0 * stats.packets_retransmitted / stats.packets_sent);
    } else {
        printf("Transfer failed\n");
    }
    
    rdt_destroy(conn);
    return 0;
}