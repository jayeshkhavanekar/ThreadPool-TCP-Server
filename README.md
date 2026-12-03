# ThreadPool-TCP-Server

A multithreaded TCP server built from scratch in **C++17** using POSIX sockets, a fixed-size thread pool, and a thread-safe task queue.

## Overview

This project implements a concurrent TCP server that handles multiple client connections using a fixed pool of worker threads.

Instead of creating a new thread for every client connection, the server uses a shared task queue to distribute incoming client connections among four worker threads.

The project focuses on understanding TCP socket programming, concurrency, thread synchronization, and server-side connection handling.

## Architecture

```text
                 TCP Clients
                      |
                      |
               Listening Socket
                      |
                      |
                Main Thread
                      |
                      |
                 Task Queue
                (FIFO Queue)
                      |
          +-----------+-----------+-----------+
          |           |           |           |  
       Worker 1    Worker 2    Worker 3    Worker 4
          |           |           |           |
          +-----------+-----------+-----------+
                      |
               Client Handling
                      |
                TCP Response
```

### How it works

1. The server creates a listening TCP socket.
2. The main thread accepts incoming client connections.
3. Each accepted client socket descriptor is added to a shared task queue.
4. Four worker threads continuously wait for available tasks.
5. A worker retrieves a client socket from the queue and processes the connection.
6. After processing, the worker closes the client connection and waits for another task.

## Features

- TCP socket programming using POSIX sockets.
- Fixed-size thread pool with 4 worker threads.
- Thread-safe FIFO task queue.
- Synchronization using `std::mutex` and `std::condition_variable`.
- Custom length-prefixed TCP communication protocol.
- `sendAll()` and `recvAll()` for reliable message transmission.
- Basic graceful shutdown handling using `SIGINT`.
- Concurrent client connection handling.

## Communication Protocol

The server uses a custom length-prefixed message protocol.

Each message consists of:

| Field | Size |
|---|---:|
| Message Length | 4 bytes |
| Payload | Variable |

### Header format

- The message length is represented using a 32-bit unsigned integer (`uint32_t`).
- The header is encoded in big-endian byte order.
- The maximum accepted payload size is 4096 bytes.

```text
+----------------------+----------------------+
|     4-byte Header    |    Message Payload   |
+----------------------+----------------------+
```

The receiver first reads the 4-byte header to determine the payload length, then reads the corresponding payload.

This framing mechanism allows the application to identify message boundaries over TCP's continuous byte stream.

## Project Structure

```text
ThreadPool-TCP-Server/
│
├── server.cpp
├── client.cpp
│
├── network_utilities.cpp
├── network_utilities.h
│
├── task_queue.cpp
├── task_queue.h
│
├── thread_pool.cpp
├── thread_pool.h
│
├── README.md
└── .gitignore
```

| File | Responsibility |
|---|---|
| `server.cpp` | Creates the listening socket and accepts client connections. |
| `client.cpp` | Implements the TCP client. |
| `network_utilities.cpp` | Implements message transmission utilities. |
| `network_utilities.h` | Declares network utility functions. |
| `task_queue.cpp` | Implements the thread-safe task queue. |
| `task_queue.h` | Declares the task queue. |
| `thread_pool.cpp` | Implements the fixed-size worker thread pool. |
| `thread_pool.h` | Declares the thread pool. |

## Build Instructions

### Requirements

- Linux / WSL Ubuntu
- GCC / G++ compiler
- C++17 support
- POSIX socket API
- POSIX threads

### Compile the server

```bash
g++ -std=c++17 -Wall -Wextra -pthread \
server.cpp task_queue.cpp thread_pool.cpp network_utilities.cpp \
-o server
```

### Compile the client

```bash
g++ -std=c++17 -Wall -Wextra \
client.cpp network_utilities.cpp -o client
```

## Running the Project

Start the server:

```bash
./server
```

In another terminal, start the client:

```bash
./client
```

The server listens on port `8080`.

Press `Ctrl + C` in the server terminal to initiate shutdown.

## Concepts Practiced

- TCP socket lifecycle
- Client-server communication
- Blocking I/O
- Message framing over TCP
- Thread creation and management
- Producer-consumer architecture
- Mutexes and condition variables
- Task scheduling and worker threads
- Concurrent connection handling
- Graceful server shutdown

## Motivation

This project is part of my journey toward understanding Linux systems programming, network programming, and distributed systems by building core infrastructure from scratch.
