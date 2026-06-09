#ifndef EVENT_DRIVEN_WORKER_H
#define EVENT_DRIVEN_WORKER_H

#include <iostream>
#include <condition_variable>
#include <thread>
#include <queue>
#include <mutex>
#include <functional>

template <class T>
class EventDrivenWorker
{
private:
    std::mutex queue_mutex;
    bool stop_requested = false;
    std::thread worker;
    std::queue<T> event_queue;
    std::condition_variable cv;
    std::function<void(T)> task;
    void run(){
        while (true)
        {
            T data{};
            {
                std::unique_lock<std::mutex> lock(queue_mutex);
                cv.wait(lock, [this]{ return !event_queue.empty() || stop_requested; });
                if(event_queue.empty() && stop_requested){
                    break;
                }
                data = event_queue.front();
                event_queue.pop();
            }
            // process the task
            if (data)processTask(data);
            // writing it in sdcard
        }
    };
    void processTask(T data)
    {
        std::cout << "Process Task in progress" << std::endl;
        task(data);
    }

public:
    ~EventDrivenWorker()
    {
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            stop_requested = true;
        }
        cv.notify_one();
        // merge the thread into main
        if (worker.joinable())
        {
            worker.join();
        }
    }
    void start_worker(std::function<void(T)> custom_task)
    {
        this->task = custom_task;
        worker = std::thread(&EventDrivenWorker::run, this);
        
    }
    void push_event(T data)
    {
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            event_queue.push(data);
        }
        cv.notify_one();
    }
};

#endif