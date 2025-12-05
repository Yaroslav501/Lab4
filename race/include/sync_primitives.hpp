// sync_primitives.hpp

#pragma once
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <thread>

// SpinWait — отдельная сущность
class SpinWait {
    int count = 0;
public:
    void spin_once();  // Выполнить один шаг ожидания
    void reset();      // Сбросить внутренний счётчик
};

// SpinWaitMutex — примитив взаимного исключения
class SpinWaitMutex {
    std::atomic<bool> locked{false};
    SpinWait waiter;
public:
    void lock();
    void unlock();
};

class SpinLock {
    std::atomic<bool> flag{false};
public:
    void lock();
    void unlock();
};

struct Monitor {
    std::mutex mtx;
    std::condition_variable cv;
    bool ready = true;
    void enter();
    void exit();
};

class CountingSemaphore {
    std::mutex mtx;
    std::condition_variable cv;
    unsigned int count; // ← ЭТО СЧЁТЧИК: сколько потоков может войти
public:
    explicit CountingSemaphore(unsigned int initial = 1) : count(initial) {}
    void acquire();  // уменьшает счётчик
    void release();  // увеличивает счётчик
};

class Barrier {
    std::atomic<int> arrived{0};
    const int total;
public:
    explicit Barrier(int count) : total(count) {}
    void arrive_and_wait();
};
