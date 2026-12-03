#ifndef TASK_QUEUE_H
#define TASK_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>

using namespace std;

class TaskQueue
{
private:
    queue<int> tasks;
    mutex queue_mutex;
    condition_variable condition;
    bool stopping = false;

public:
    bool push(int client_fd);
    int pop();
    void stop();
};

#endif