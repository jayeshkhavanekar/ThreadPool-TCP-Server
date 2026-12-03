#include "task_queue.h"

bool TaskQueue::push(int client_fd){
    {
        lock_guard<mutex> lock(queue_mutex);
        if (stopping){
            return false;
        }
        tasks.push(client_fd);
    }
    condition.notify_one();
    return true;
}

int TaskQueue::pop(){

    unique_lock<mutex> lock(queue_mutex);
    condition.wait(lock, [this](){
        return stopping || !tasks.empty();
    });

    if (tasks.empty()){
        return -1;
    }

    int client_fd = tasks.front();
    tasks.pop();
    return client_fd;
}

void TaskQueue::stop(){
    {
        lock_guard<mutex> lock(queue_mutex);
        stopping = true;
    }

    condition.notify_all();
}