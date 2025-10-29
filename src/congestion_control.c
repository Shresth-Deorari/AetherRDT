#include "congestion_control.h"
#include "logger.h"
#include <math.h>

#define ALPHA 0.125
#define BETA 0.25
#define INITIAL_RTO_MS 1000
#define MSS 512
#define INITIAL_CWND MSS
#define INITIAL_SSTHRESH (64 * MSS)

void rdt_cc_init(rdt_congestion_t* cc) {
    cc->estimated_rtt = INITIAL_RTO_MS;
    cc->dev_rtt = 0;
    cc->cwnd = INITIAL_CWND;
    cc->ssthresh = INITIAL_SSTHRESH;
    cc->dup_ack_count = 0;
    cc->last_ack = 0;
}

void rdt_cc_update_rtt(rdt_congestion_t* cc, uint32_t sample_rtt_ms) {
    if (cc->estimated_rtt == INITIAL_RTO_MS) {
        cc->estimated_rtt = sample_rtt_ms;
        cc->dev_rtt = sample_rtt_ms / 2.0;
    } else {
        cc->dev_rtt = (1 - BETA) * cc->dev_rtt + BETA * fabs(sample_rtt_ms - cc->estimated_rtt);
        cc->estimated_rtt = (1 - ALPHA) * cc->estimated_rtt + ALPHA * sample_rtt_ms;
    }
}

uint32_t rdt_cc_get_timeout(const rdt_congestion_t* cc) {
    uint32_t timeout = (uint32_t)(cc->estimated_rtt + 4 * cc->dev_rtt);
    return timeout < 100 ? 100 : timeout; // Min 100ms
}

void rdt_cc_on_ack(rdt_congestion_t* cc) {
    uint32_t old_cwnd = cc->cwnd;
    
    if (cc->cwnd < cc->ssthresh) {
        // Slow start
        cc->cwnd += MSS;
    } else {
        // Congestion avoidance
        cc->cwnd += MSS * MSS / cc->cwnd;
    }
    
    cc->dup_ack_count = 0;
    rdt_log_congestion_event("ACK", old_cwnd, cc->cwnd);
}

void rdt_cc_on_timeout(rdt_congestion_t* cc) {
    uint32_t old_cwnd = cc->cwnd;
    
    cc->ssthresh = cc->cwnd / 2;
    cc->cwnd = MSS;
    cc->dup_ack_count = 0;
    
    rdt_log_congestion_event("TIMEOUT", old_cwnd, cc->cwnd);
}

void rdt_cc_on_dup_ack(rdt_congestion_t* cc) {
    cc->dup_ack_count++;
    
    if (cc->dup_ack_count == 3) {
        uint32_t old_cwnd = cc->cwnd;
        cc->ssthresh = cc->cwnd / 2;
        cc->cwnd = cc->ssthresh + 3 * MSS;
        rdt_log_congestion_event("3DupACK", old_cwnd, cc->cwnd);
    }
}

uint32_t rdt_cc_get_window_size(const rdt_congestion_t* cc) {
    return cc->cwnd / MSS;
}