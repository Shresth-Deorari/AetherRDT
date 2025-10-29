#ifdef _WIN32
#include "socket_layer.h"
#include "utils.h"
#include <winsock2.h>
#include <ws2tcpip.h>

int rdt_socket_create(int port) {
    SOCKET sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sockfd == INVALID_SOCKET) return RDT_ERROR;
    
    // Set non-blocking
    u_long mode = 1;
    ioctlsocket(sockfd, FIONBIO, &mode);
    
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        closesocket(sockfd);
        return RDT_ERROR;
    }
    
    return (int)sockfd;
}

int rdt_socket_send(int sockfd, const void* data, size_t len, const struct sockaddr_in* dest) {
    return sendto(sockfd, (const char*)data, (int)len, 0, (struct sockaddr*)dest, sizeof(*dest));
}

int rdt_socket_recv(int sockfd, void* buffer, size_t len, struct sockaddr_in* src) {
    int srclen = sizeof(*src);
    return recvfrom(sockfd, (char*)buffer, (int)len, 0, (struct sockaddr*)src, &srclen);
}

void rdt_socket_close(int sockfd) {
    closesocket(sockfd);
}

#endif