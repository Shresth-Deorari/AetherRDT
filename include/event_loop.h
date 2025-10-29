#ifndef EVENT_LOOP_H
#define EVENT_LOOP_H

#include <sys/epoll.h>

typedef struct rdt_event_loop rdt_event_loop_t;

typedef enum {
    RDT_EVENT_READ = EPOLLIN,
    RDT_EVENT_WRITE = EPOLLOUT,
    RDT_EVENT_ERROR = EPOLLERR
} rdt_event_type_t;

typedef void (*rdt_event_callback_t)(int fd, rdt_event_type_t events, void* user_data);

// Event loop operations
rdt_event_loop_t* rdt_event_loop_create(void);
int rdt_event_loop_add_fd(rdt_event_loop_t* loop, int fd, rdt_event_type_t events, 
                          rdt_event_callback_t callback, void* user_data);
int rdt_event_loop_run(rdt_event_loop_t* loop, int timeout_ms);
void rdt_event_loop_destroy(rdt_event_loop_t* loop);

#endif