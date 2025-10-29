# Event-Driven I/O Architecture

## Epoll-Based Concurrency Model

### Traditional Blocking I/O Problems
```c
// Blocking approach - inefficient
while (packets_remaining) {
    recv(sockfd, buffer, size, 0);  // Blocks entire thread
    process_packet(buffer);
    send_ack(sockfd, ack);
}
```

### Epoll Event-Driven Solution
```c
// Non-blocking event loop
int epoll_fd = epoll_create1(0);
epoll_ctl(epoll_fd, EPOLL_CTL_ADD, sockfd, &event);

while (running) {
    int nfds = epoll_wait(epoll_fd, events, MAX_EVENTS, timeout);
    for (int i = 0; i < nfds; i++) {
        handle_socket_event(events[i].data.fd, events[i].events);
    }
}
```

## Performance Benefits

### 1. CPU Efficiency
- **No blocking**: Thread never waits idle for I/O
- **Event multiplexing**: Single thread handles multiple connections
- **Reduced context switching**: No thread-per-connection overhead

### 2. Memory Efficiency
- **Single event loop**: Minimal thread stack overhead
- **Shared buffers**: Efficient memory utilization
- **No thread synchronization**: Eliminates mutex/lock overhead

### 3. Scalability
- **O(1) event notification**: Epoll scales to thousands of connections
- **Adaptive timeout**: Dynamic timeout based on RTT estimation
- **Batched processing**: Handle multiple events per system call

## Implementation Details

### Event Registration
```c
struct epoll_event ev;
ev.events = EPOLLIN | EPOLLOUT;
ev.data.fd = sockfd;
epoll_ctl(epoll_fd, EPOLL_CTL_ADD, sockfd, &ev);
```

### Adaptive Timeout
```c
// Timeout based on RTT estimation
uint32_t timeout = estimated_rtt + 4 * dev_rtt;
int events = epoll_wait(epoll_fd, events, MAX_EVENTS, timeout);
```

### Event Processing
```c
void handle_socket_event(int fd, uint32_t events) {
    if (events & EPOLLIN) {
        // Non-blocking receive
        int bytes = recv(fd, buffer, size, MSG_DONTWAIT);
        if (bytes > 0) process_packet(buffer, bytes);
    }
    if (events & EPOLLOUT) {
        // Ready to send
        send_pending_packets(fd);
    }
}
```

This architecture enables high-performance, low-latency networking suitable for trading systems and real-time applications.