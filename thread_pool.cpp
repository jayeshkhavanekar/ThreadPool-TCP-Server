#include "thread_pool.h"

ThreadPool::ThreadPool(TaskQueue& queue, function<void(int)>client_handler) :task_queue(queue), handler(client_handler){
    for (int i = 0; i < WORKER_COUNT; i++){
        workers.emplace_back(&ThreadPool::worker, this);
    }
}

void ThreadPool::worker(){
    while (true){
        int client_fd = task_queue.pop();
        if (client_fd == -1){
            break;
        }
        handler(client_fd);
    }
}

ThreadPool::~ThreadPool(){
    task_queue.stop();
    for (thread& worker_thread : workers){
        if (worker_thread.joinable()){
            worker_thread.join();
        }
    }
}