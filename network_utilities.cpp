#include "network_utilities.h"

#include <sys/socket.h>
#include <cerrno>
#include <cstring>

bool sendAll(int socket_fd, const char* buffer, size_t length){
    size_t total_sent = 0;

    while (total_sent < length){
        ssize_t bytes_sent = send(socket_fd, buffer + total_sent, length - total_sent, MSG_NOSIGNAL);

        if (bytes_sent == -1){
            if (errno == EINTR)
                continue;
            return false;
        }
        if (bytes_sent == 0)
            return false;
        total_sent += bytes_sent;
    }
    return true;
}

bool recvAll(int socket_fd, char* buffer, size_t length){
    size_t total_received = 0;

    while (total_received < length){
        ssize_t bytes_received = recv(socket_fd, buffer + total_received, length - total_received, 0);

        if(bytes_received == -1){
            if (errno == EINTR)
                continue;
            return false;
        }

        if (bytes_received == 0)
            return false;
        total_received += bytes_received;
    }

    return true;
}