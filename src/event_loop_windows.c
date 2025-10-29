#ifdef _WIN32
#include "event_loop.h"
#include "utils.h"
#include <winsock2.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 64

typedef struct {
    int fd;
    rdt_event_callback_t callback;
    void* user_data;
} fd_info_t;

struct rdt_event_loop {
    fd_set read_fds;
    fd_set write_fds;
    fd_info_t fd_map[1024];
    int max_fd;
    int fd_count;
};

rdt_event_loop_t* rdt_event_loop_create(void) {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2,2), &wsaData);
    
    rdt_event_loop_t* loop = malloc(sizeof(rdt_event_loop_t));
    if (!loop) return NULL;
    
    FD_ZERO(&loop->read_fds);
    FD_ZERO(&loop->write_fds);
    memset(loop->fd_map, 0, sizeof(loop->fd_map));
    loop->max_fd = 0;
    loop->fd_count = 0;
    
    return loop;
}

int rdt_event_loop_add_fd(rdt_event_loop_t* loop, int fd, rdt_event_type_t events, 
                          rdt_event_callback_t callback, void* user_data) {
    if (events & RDT_EVENT_READ) {
        FD_SET(fd, &loop->read_fds);
    }
    if (events & RDT_EVENT_WRITE) {
        FD_SET(fd, &loop->write_fds);
    }
    
    loop->fd_map[fd].fd = fd;
    loop->fd_map[fd].callback = callback;
    loop->fd_map[fd].user_data = user_data;
    
    if (fd > loop->max_fd) {
        loop->max_fd = fd;
    }
    loop->fd_count++;
    
    return RDT_SUCCESS;
}

int rdt_event_loop_run(rdt_event_loop_t* loop, int timeout_ms) {
    fd_set read_fds = loop->read_fds;
    fd_set write_fds = loop->write_fds;
    
    struct timeval timeout;
    timeout.tv_sec = timeout_ms / 1000;
    timeout.tv_usec = (timeout_ms % 1000) * 1000;
    
    int result = select(loop->max_fd + 1, &read_fds, &write_fds, NULL, &timeout);
    
    if (result == SOCKET_ERROR) return RDT_ERROR;
    if (result == 0) return RDT_TIMEOUT;
    
    int events_processed = 0;
    for (int fd = 0; fd <= loop->max_fd; fd++) {
        rdt_event_type_t events = 0;
        
        if (FD_ISSET(fd, &read_fds)) {
            events |= RDT_EVENT_READ;
        }
        if (FD_ISSET(fd, &write_fds)) {
            events |= RDT_EVENT_WRITE;
        }
        
        if (events && loop->fd_map[fd].callback) {
            loop->fd_map[fd].callback(fd, events, loop->fd_map[fd].user_data);
            events_processed++;
        }
    }
    
    return events_processed;
}

void rdt_event_loop_destroy(rdt_event_loop_t* loop) {
    if (loop) {
        free(loop);
        WSACleanup();
    }
}

#endif