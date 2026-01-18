#include "ThreadPool.h"

ThreadPool::ThreadPool() : initThreadSize(0), threadSizeThreshold(MAX_THREAD_SIZE), \
curThreadSize(0), idleThreadSize(0), taskSize(0), taskQueueMaxThreshold(MAX_TASK_SIZE), \
poolMode(PoolMode::MODE_FIXED), isPoolRunning(false) {

}

ThreadPool::~ThreadPool() {
    isPoolRunning = false;

    std::unique_lock<std::mutex> lock(taskQueueMtx);
    notEmpty.notify_all();
    exitCond.wait(lock, [&]() -> bool {return threads.size() == 0; });
}

void ThreadPool::setMode(PoolMode mode) {
    if (isPoolRunning) {
        return;
    }
    poolMode = mode;
}

void ThreadPool::setThreadSizeMaxThreshold(size_t threshold) {
    if (isPoolRunning) {
        return;
    }
    threadSizeThreshold = threshold;
}

void ThreadPool::setTaskQueueMaxThreshold(size_t threshold) {
    if (isPoolRunning) {
        return;
    }
    taskQueueMaxThreshold = threshold;
}

void ThreadPool::start(size_t initThreadSize_) {
    isPoolRunning = true;

    initThreadSize = initThreadSize_;
    curThreadSize = initThreadSize_;

    for (int i = 0; i < initThreadSize_; i++) {
        auto ptr = std::make_unique<Thread>(std::bind(&ThreadPool::threadFunc, this, std::placeholders::_1));
        int threadId = ptr->getThreadId();
        threads.emplace(threadId, std::move(ptr));
    }

    // 此处有疑问，刚开始线程的id是从0开始的，后续cached模式是否会改变id值？
    for (int i = 0; i < initThreadSize_; i++) {
        threads[i]->start();
        idleThreadSize++;
    }
}

void ThreadPool::threadFunc(int threadId) {
    auto lastTime = std::chrono::high_resolution_clock().now();

    for (;;) {
        Task task;
        {
            std::unique_lock<std::mutex> lock(taskQueueMtx);
            std::cout << "thread id = " << std::this_thread::get_id() << "尝试获取任务..." << std::endl;

            while (taskQueue.size() == 0) {
                if (!isPoolRunning) {
                    threads.erase(threadId);
                    std::cout << "thread id = " << std::this_thread::get_id() << "exit!" << std::endl;
                    exitCond.notify_all();
                    return;
                }
            }
        }
    }
}