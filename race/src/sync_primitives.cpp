// src/sync_primitives.cpp

#include "sync_primitives.hpp"
#include <thread>
#include <chrono>

// === SpinWait ===
void SpinWait::spin_once() {
    if (count < 10) {
#ifdef _MSC_VER
        _mm_pause();
#elif defined(__x86_64__) || defined(__i386__)
        __builtin_ia32_pause();
#else
        std::this_thread::yield();
#endif
        ++count;
    } else if (count < 20) {
        std::this_thread::yield();
        ++count;
    } else {
        std::this_thread::sleep_for(std::chrono::nanoseconds(1));
        count = 0;
    }
}

void SpinWait::reset() {
    count = 0;
}

// === SpinWaitMutex ===
void SpinWaitMutex::lock() {
    waiter.reset();
    bool expected = false;
    while (!locked.compare_exchange_weak(expected, true, std::memory_order_acquire)) {
        expected = false;
        waiter.spin_once();
    }
}

void SpinWaitMutex::unlock() {
    locked.store(false, std::memory_order_release);
}

// === SpinLock ===
void SpinLock::lock() {
    while (flag.exchange(true, std::memory_order_acquire)) {
#ifdef _MSC_VER
        _mm_pause();
#elif defined(__x86_64__) || defined(__i386__)
        __builtin_ia32_pause();
#else
        std::this_thread::yield();
#endif
    }
}

void SpinLock::unlock() {
    flag.store(false, std::memory_order_release);
}

// === Monitor ===
void Monitor::enter() {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this] { return ready; });
    ready = false;
}

void Monitor::exit() {
    std::lock_guard<std::mutex> lock(mtx);
    ready = true;
    cv.notify_one();
}

// === CountingSemaphore === (вместо BinarySemaphore)
void CountingSemaphore::acquire() {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this] { return count > 0; });
    --count;
}

void CountingSemaphore::release() {
    std::lock_guard<std::mutex> lock(mtx);
    ++count;
    cv.notify_one();
}

// === Barrier ===
void Barrier::arrive_and_wait() {
    arrived.fetch_add(1, std::memory_order_relaxed);
    while (arrived.load(std::memory_order_acquire) < total) {
#ifdef _MSC_VER
        _mm_pause();
#elif defined(__x86_64__) || defined(__i386__)
        __builtin_ia32_pause();
#else
        std::this_thread::yield();
#endif
    }
}
