
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <cstdint>
#include <cerrno>

#include "network_utilities.h"

using namespace std;

int main(){

    //Create socket
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd == -1){
        cerr << "Socket creation failed\n";
        return 1;
    }

    //Define server address
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    //Connect to server
    if(connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1){
        cerr << "Connection failed\n";
        close(client_fd);
        return 1;
    }

    cout << "Connected to server!\n";

    //Prepare message
    const char* message = "Hello from client!";
    uint32_t message_length = strlen(message);
    uint32_t network_length = htonl(message_length);

    //Send 4-byte header
    if (!sendAll(client_fd, (char*)&network_length, sizeof(network_length))){
        cerr << "Failed to send message header\n";
        close(client_fd);
        return 1;
    }

    //Send payload
    if (!sendAll(client_fd, message, message_length)){
        cerr << "Failed to send message payload\n";
        close(client_fd);
        return 1;
    }

    //Receive response header
    uint32_t response_header = 0;
    if (!recvAll(client_fd, (char*)&response_header, sizeof(response_header))){
        cerr << "Failed to receive response header\n";
        close(client_fd);
        return 1;
    }

    uint32_t response_length = ntohl(response_header);
    if (response_length > 4096){
        cerr << "Response too large\n";
        close(client_fd);
        return 1;
    }

    //Receive response payload
    char buffer[4097] = {0};
    if (!recvAll(client_fd, buffer, response_length)){
        cerr << "Failed to receive response payload\n";
        close(client_fd);
        return 1;
    }

    buffer[response_length] = '\0';
    cout << "Server: " << buffer << endl;

    //Close socket
    close(client_fd);

    return 0;
}
