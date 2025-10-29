#ifndef CONGESTION_CONTROL_H
#define CONGESTION_CONTROL_H

#include <stdint.h>

typedef struct {
    double estimated_rtt;
    double dev_rtt;
    uint32_t cwnd;
    uint32_t ssthresh;
    int dup_ack_count;
    uint32_t last_ack;
} rdt_congestion_t;

// RTT estimation (Jacobson/Karels)
void rdt_cc_init(rdt_congestion_t* cc);
void rdt_cc_update_rtt(rdt_congestion_t* cc, uint32_t sample_rtt_ms);
uint32_t rdt_cc_get_timeout(const rdt_congestion_t* cc);

// AIMD congestion control
void rdt_cc_on_ack(rdt_congestion_t* cc);
void rdt_cc_on_timeout(rdt_congestion_t* cc);
void rdt_cc_on_dup_ack(rdt_congestion_t* cc);
uint32_t rdt_cc_get_window_size(const rdt_congestion_t* cc);

#endif