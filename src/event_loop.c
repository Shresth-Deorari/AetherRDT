#include "event_loop.h"
#include "utils.h"
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_EVENTS 64

typedef struct {
    int fd;
    rdt_event_callback_t callback;
    void* user_data;
} fd_info_t;

struct rdt_event_loop {
    int epoll_fd;
    struct epoll_event events[MAX_EVENTS];
    fd_info_t fd_map[1024];
    int fd_count;
};

rdt_event_loop_t* rdt_event_loop_create(void) {
    rdt_event_loop_t* loop = malloc(sizeof(rdt_event_loop_t));
    if (!loop) return NULL;
    
    loop->epoll_fd = epoll_create1(0);
    if (loop->epoll_fd == -1) {
        free(loop);
        return NULL;
    }
    
    memset(loop->fd_map, 0, sizeof(loop->fd_map));
    loop->fd_count = 0;
    
    return loop;
}

int rdt_event_loop_add_fd(rdt_event_loop_t* loop, int fd, rdt_event_type_t events, 
                          rdt_event_callback_t callback, void* user_data) {
    struct epoll_event ev;
    ev.events = events;
    ev.data.fd = fd;
    
    if (epoll_ctl(loop->epoll_fd, EPOLL_CTL_ADD, fd, &ev) == -1) {
        return RDT_ERROR;
    }
    
    loop->fd_map[fd].fd = fd;
    loop->fd_map[fd].callback = callback;
    loop->fd_map[fd].user_data = user_data;
    loop->fd_count++;
    
    return RDT_SUCCESS;
}

int rdt_event_loop_run(rdt_event_loop_t* loop, int timeout_ms) {
    int nfds = epoll_wait(loop->epoll_fd, loop->events, MAX_EVENTS, timeout_ms);
    
    if (nfds == -1) return RDT_ERROR;
    if (nfds == 0) return RDT_TIMEOUT;
    
    for (int i = 0; i < nfds; i++) {
        int fd = loop->events[i].data.fd;
        fd_info_t* info = &loop->fd_map[fd];
        
        if (info->callback) {
            info->callback(fd, loop->events[i].events, info->user_data);
        }
    }
    
    return nfds;
}

void rdt_event_loop_destroy(rdt_event_loop_t* loop) {
    if (loop) {
        close(loop->epoll_fd);
        free(loop);
    }
}