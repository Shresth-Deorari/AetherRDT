#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/time.h>

static FILE* log_file = NULL;

uint32_t rdt_get_timestamp_ms(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

uint32_t rdt_time_diff_ms(uint32_t start, uint32_t end) {
    return (end >= start) ? (end - start) : (UINT32_MAX - start + end + 1);
}

void rdt_log_init(const char* filename) {
    if (log_file) fclose(log_file);
    log_file = fopen(filename, "w");
}

void rdt_log(rdt_log_level_t level, const char* fmt, ...) {
    const char* level_str[] = {"ERROR", "WARN", "INFO", "DEBUG"};
    FILE* out = log_file ? log_file : stdout;
    
    fprintf(out, "[%s] ", level_str[level]);
    
    va_list args;
    va_start(args, fmt);
    vfprintf(out, fmt, args);
    va_end(args);
    
    fprintf(out, "\n");
    fflush(out);
}

int rdt_loss_sim_init(rdt_loss_sim_t* sim, float prob, uint32_t seed) {
    sim->loss_prob = prob;
    sim->seed = seed;
    sim->counter = 0;
    srand(seed);
    return RDT_SUCCESS;
}

int rdt_loss_sim_should_drop(rdt_loss_sim_t* sim) {
    sim->counter++;
    return (rand() / (float)RAND_MAX) < sim->loss_prob;
}