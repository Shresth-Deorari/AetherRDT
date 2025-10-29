#ifndef LOGGER_H
#define LOGGER_H

#include "utils.h"

// Performance logging
void rdt_log_rtt(uint32_t seq_num, uint32_t rtt_ms, uint32_t window_size);
void rdt_log_retransmission(uint32_t seq_num, const char* reason);
void rdt_log_congestion_event(const char* event, uint32_t old_cwnd, uint32_t new_cwnd);

#endif