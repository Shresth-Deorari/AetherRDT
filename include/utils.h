#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <time.h>

// Time utilities
uint32_t rdt_get_timestamp_ms(void);
uint32_t rdt_time_diff_ms(uint32_t start, uint32_t end);

// Error codes
#define RDT_SUCCESS 0
#define RDT_ERROR -1
#define RDT_TIMEOUT -2

// Logging
typedef enum {
    RDT_LOG_ERROR,
    RDT_LOG_WARN,
    RDT_LOG_INFO,
    RDT_LOG_DEBUG
} rdt_log_level_t;

void rdt_log_init(const char* filename);
void rdt_log(rdt_log_level_t level, const char* fmt, ...);

// Random loss simulation
typedef struct {
    float loss_prob;
    uint32_t seed;
    uint32_t counter;
} rdt_loss_sim_t;

int rdt_loss_sim_init(rdt_loss_sim_t* sim, float prob, uint32_t seed);
int rdt_loss_sim_should_drop(rdt_loss_sim_t* sim);

#endif