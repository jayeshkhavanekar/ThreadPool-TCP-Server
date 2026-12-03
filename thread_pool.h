#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <vector>
#include <thread>
#include <functional>

#include "task_queue.h"

using namespace std;

class ThreadPool{
    
private:
    static const int WORKER_COUNT = 4;
    TaskQueue& task_queue;
    vector<thread> workers;
    function<void(int)> handler;
    void worker();

public:
    ThreadPool(TaskQueue& queue, function<void(int)> client_handler);
    ~ThreadPool();
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
};

#endif