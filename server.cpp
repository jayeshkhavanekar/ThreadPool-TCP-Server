#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <arpa/inet.h>
#include <cstdint>
#include <cerrno>
#include<csignal>

#include "network_utilities.h"
#include "task_queue.h"
#include "thread_pool.h"

using namespace std;

//graceful shutdown crtl c
volatile sig_atomic_t shutdown_requested = 0;
void handleSignal(int signal){
    if(signal == SIGINT){
        shutdown_requested = 1;
    }
}

//Handle client connection
void handleClient(int client_fd){
    cout << "\nClient connected! FD: " << client_fd << endl;
    //Receive 4-byte header
    uint32_t network_length = 0;

    if(!recvAll(client_fd, (char*)&network_length, sizeof(network_length))){
        cerr << "Failed to receive header\n";
        close(client_fd);
        return;
    }

    uint32_t message_length = ntohl(network_length);

    //Validate message length
    if(message_length > 4096){
        cerr << "Message too large\n";
        close(client_fd);
        return;
    }

    //Receive payload
    char buffer[4097] = {0};
    if(!recvAll(client_fd, buffer, message_length)){
        cerr << "Failed to receive payload\n";
        close(client_fd);
        return;
    }

    buffer[message_length] = '\0';
    cout << "Client: " << buffer << endl;

    //Prepare response
    const char* message = "Hello from server!";
    uint32_t response_length = strlen(message);
    uint32_t response_header = htonl(response_length);

    //Send header
    if(!sendAll(client_fd, (char*)&response_header, sizeof(response_header))){
        cerr << "Failed to send header\n";
        close(client_fd);
        return;
    }

    //Send payload
    if(!sendAll(client_fd, message, response_length)){
        cerr << "Failed to send payload\n";
        close(client_fd);
        return;
    }

    cout<< "Response sent!\n";

    //Close client connection
    close(client_fd);
    cout << "Client disconnected.\n";
}

int main(){

    //for graceful shutdown
    struct sigaction sa{};
    sa.sa_handler = handleSignal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if(sigaction(SIGINT, &sa, nullptr) == -1){
        cerr << "Signal registration failed\n";
        return 1;
    }


    //Create socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1){
        cerr << "Socket creation failed\n";
        return 1;
    }

    //Define server address
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    //Bind socket
    if(bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1){
        cerr << "Bind failed: " << strerror(errno) << endl;
        close(server_fd);
        return 1;
    }

    //Listen
    if (listen(server_fd, 5) == -1){
        cerr << "Listen failed\n";
        close(server_fd);
        return 1;
    }

    cout<< "Server listening on port 8080...\n";

    //Create shared task queue
    TaskQueue task_queue;

    //Creating threadpool with 4 threads
    ThreadPool thread_pool(task_queue, handleClient);
    cout << "Thread pool started with 4 workers!\n";

    //Accept clients and enqueue their file descriptors
    while (!shutdown_requested){
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);

        if (client_fd == -1){
            if (errno == EINTR)
                continue;
            cerr << "Accept failed: " << strerror(errno) << endl;
            continue;
        }

        cout << "New connection accepted. FD: " << client_fd << endl;

        //Push client FD into shared queue
        if (!task_queue.push(client_fd)){
            cerr << "Queue is shutting down. Rejecting client.\n";
            close(client_fd);
        }
    }

    close(server_fd);

    return 0;
}