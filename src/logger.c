#include "logger.h"
#include <stdio.h>

static FILE* rtt_log = NULL;

void rdt_log_rtt(uint32_t seq_num, uint32_t rtt_ms, uint32_t window_size) {
    if (!rtt_log) {
        rtt_log = fopen("logs/rtt_trace.csv", "w");
        if (rtt_log) {
            fprintf(rtt_log, "seq_num,rtt_ms,window_size,timestamp\n");
        }
    }
    
    if (rtt_log) {
        fprintf(rtt_log, "%u,%u,%u,%u\n", seq_num, rtt_ms, window_size, rdt_get_timestamp_ms());
        fflush(rtt_log);
    }
}

void rdt_log_retransmission(uint32_t seq_num, const char* reason) {
    rdt_log(RDT_LOG_INFO, "RETX seq=%u reason=%s", seq_num, reason);
}

void rdt_log_congestion_event(const char* event, uint32_t old_cwnd, uint32_t new_cwnd) {
    rdt_log(RDT_LOG_INFO, "CC_EVENT %s: cwnd %u -> %u", event, old_cwnd, new_cwnd);
}