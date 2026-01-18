#include <thread>
#include "Thread.h"

int Thread::generateId = 0;

Thread::Thread(ThreadFunc func_) : func(func_), threadId(generateId++) {

}

void Thread::start() {
    std::thread t(func, threadId);
    t.detach();
}

int Thread::getThreadId() const {
    return threadId;
}
