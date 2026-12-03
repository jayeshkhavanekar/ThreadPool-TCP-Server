#ifndef NETWORK_UTILITIES_H
#define NETWORK_UTILITIES_H

#include <sys/types.h>
#include <cstddef>

bool sendAll(int socket_fd, const char* buffer, size_t length);
bool recvAll(int socket_fd, char* buffer, size_t length);

#endif