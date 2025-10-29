#ifndef SOCKET_LAYER_H
#define SOCKET_LAYER_H

#include <sys/socket.h>
#include <netinet/in.h>

// Socket operations
int rdt_socket_create(int port);
int rdt_socket_send(int sockfd, const void* data, size_t len, const struct sockaddr_in* dest);
int rdt_socket_recv(int sockfd, void* buffer, size_t len, struct sockaddr_in* src);
void rdt_socket_close(int sockfd);

#endif