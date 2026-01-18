#ifndef THREAD_H
#define THREAD_H

#include <functional>

/* 
    定义线程对象，包含创建线程，绑定线程要执行的任务
*/

class Thread {
public:
    using ThreadFunc = std::function<void(int)>; // 添加此行

    Thread(ThreadFunc func_);
    ~Thread() = default;

    void start();
    int getThreadId() const;
private:
    ThreadFunc func;
    static int generateId;
    int threadId;
};

#endif // !THREAD_H
