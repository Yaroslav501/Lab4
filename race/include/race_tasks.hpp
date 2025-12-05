// race_tasks.hpp

#pragma once
#include <string>
#include <mutex>
#include "sync_primitives.hpp"

extern const int ITERATIONS_PER_THREAD;

void race_with_mutex(std::string& buffer, std::mutex& mtx);
void race_with_spinlock(std::string& buffer, SpinLock& lock);
void race_with_monitor(std::string& buffer, Monitor& mon);
void race_with_counting_semaphore(std::string& buffer, CountingSemaphore& sem);
void race_with_spinwait_mutex(std::string& buffer, SpinWaitMutex& mtx);
void race_with_barrier(Barrier& barrier, int iterations);
