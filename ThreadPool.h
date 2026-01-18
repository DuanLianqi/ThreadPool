#ifndef THREADPOOL_H
#define THREADPOOL_H

#include <unordered_map>
#include <memory>
#include <atomic>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <iostream>

#include "Thread.h"

constexpr int MAX_THREAD_SIZE = 4;
constexpr int MAX_TASK_SIZE = 1024;

enum class PoolMode : int {
    MODE_FIXED = 1,
    MODE_CACHED = 2
};

class ThreadPool {
public:
    ThreadPool();
    ~ThreadPool();

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    void setMode(PoolMode mode);
    void setThreadSizeMaxThreshold(size_t threshold);
    void setTaskQueueMaxThreshold(size_t threshold);




    void start(size_t initThreadSize = std::thread::hardware_concurrency());

private:
    void threadFunc(int threadId);

private:
    std::unordered_map<int, std::unique_ptr<Thread>> threads;   // 线程池中线程列表
    size_t initThreadSize;                                      // 初始时的线程数量
    size_t threadSizeThreshold;                                 // 线程数量的上限阈值
    std::atomic_size_t curThreadSize;                           // 当前线程池中线程的数量
    std::atomic_size_t idleThreadSize;                          // 当前线程池中空闲的线程数量

    using Task = std::function<void()>;                         // 定义任务类型
    std::queue<Task> taskQueue;                                 // 线程池的任务队列
    std::atomic_size_t taskSize;                                // 任务队列中任务的数量
    size_t taskQueueMaxThreshold;                               // 任务队列中数量的上限阈值

    std::mutex taskQueueMtx;                                    // 保证线程取任务队列时的线程安全
    std::condition_variable notFull;                            // 任务不满时的条件变量
    std::condition_variable notEmpty;                           // 任务不空时的条件变量
    std::condition_variable exitCond;                           // 线程资源全部回收的条件变量
    std::atomic_bool isPoolRunning;                             // 当前线程池的状态

    PoolMode poolMode;
};

#endif // !THREADPOOL_H
