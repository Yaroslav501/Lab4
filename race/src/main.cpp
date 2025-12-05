// main.cpp

#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>
#include <mutex>
#include "sync_primitives.hpp"
#include "race_tasks.hpp"

using namespace std;
using namespace std::chrono;

const int NUM_THREADS = 4;

// Для примитивов с общим буфером
template<typename WorkFunc, typename SyncType>
void run_benchmark(const string& name, WorkFunc work, SyncType& sync) {
    cout << "→ Запуск: " << name << " ... " << flush;
    string shared_buffer;
    shared_buffer.reserve(NUM_THREADS * ITERATIONS_PER_THREAD);
    auto start = high_resolution_clock::now();
    vector<thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back(work, ref(shared_buffer), ref(sync));
    }
    for (auto& t : threads) t.join();
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start).count();
    if (shared_buffer.size() != (size_t)(NUM_THREADS * ITERATIONS_PER_THREAD)) {
        cout << "[ОШИБКА] ";
    }
    cout << "Время: " << duration << " мкс" << endl;
}

// Только для Barrier — нет общего буфера
template<typename WorkFunc>
void run_benchmark_barrier_only(const string& name, WorkFunc work, Barrier& barrier) {
    cout << "→ Запуск: " << name << " ... " << flush;
    auto start = high_resolution_clock::now();
    vector<thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        // Передаём ЯВНО 2 аргумента: barrier и iterations
        threads.emplace_back(work, ref(barrier), ITERATIONS_PER_THREAD);
    }
    for (auto& t : threads) t.join();
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start).count();
    cout << "Время: " << duration << " мкс" << endl;
}

int main() {
    cout << "=== Тест производительности примитивов синхронизации (C++17) ===\n";
    cout << "Число потоков: " << NUM_THREADS
         << ", Итераций на поток: " << ITERATIONS_PER_THREAD << "\n\n";

    {
        std::mutex mtx;
        run_benchmark("std::mutex", race_with_mutex, mtx);
    }
    {
        SpinLock lock;
        run_benchmark("SpinLock", race_with_spinlock, lock);
    }
    {
        SpinWaitMutex mtx;
        run_benchmark("SpinWaitMutex", race_with_spinwait_mutex, mtx);
    }
    {
        Monitor mon;
        run_benchmark("Monitor", race_with_monitor, mon);
    }
    // СountingSemaphore вместо BinarySemaphore
    {
        CountingSemaphore sem(1);
        run_benchmark("CountingSemaphore", race_with_counting_semaphore, sem);
    }
    {
        Barrier barr(NUM_THREADS);
        run_benchmark_barrier_only("Barrier", race_with_barrier, barr);
    }

    cout << "\n✅ Все примитивы протестированы как отдельные сущности.\n";

    return 0;
}
