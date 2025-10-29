#include "socket_layer.h"
#include "utils.h"
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int rdt_socket_create(int port) {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) return RDT_ERROR;
    
    // Set non-blocking
    int flags = fcntl(sockfd, F_GETFL, 0);
    fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);
    
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sockfd);
        return RDT_ERROR;
    }
    
    return sockfd;
}

int rdt_socket_send(int sockfd, const void* data, size_t len, const struct sockaddr_in* dest) {
    return sendto(sockfd, data, len, 0, (struct sockaddr*)dest, sizeof(*dest));
}

int rdt_socket_recv(int sockfd, void* buffer, size_t len, struct sockaddr_in* src) {
    socklen_t srclen = sizeof(*src);
    return recvfrom(sockfd, buffer, len, 0, (struct sockaddr*)src, &srclen);
}

void rdt_socket_close(int sockfd) {
    close(sockfd);
}