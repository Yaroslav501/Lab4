#include "Processing.hpp"
#include <future>
#include <vector>
#include <algorithm>

using namespace std;

// Однопоточная обработка: простой линейный проход
vector<Product> findExpiredSingleThread(const vector<Product>& products, time_t now) {
    vector<Product> expired;                    // Просроченные продукты
    for (const auto& p : products) {
        if (isExpired(p, now)) {                // Проверяем, просрочен ли продукт
            expired.push_back(p);
        }
    }
    return expired;
}

// Многопоточная обработка: разделение массива между потоками
vector<Product> findExpiredMultiThread(const vector<Product>& products, size_t numThreads, time_t now) {
    if (products.empty()) return {};

    size_t total = products.size();
    size_t chunk = (total + numThreads - 1) / numThreads; // Размер блока на поток
    vector<future<vector<Product>>> futures;    // Результатов от потоков

    // Запускаем потоки: каждый обрабатывает свой диапазон
    for (size_t i = 0; i < numThreads; ++i) {
        size_t start = i * chunk;               // Начало диапазона для i-го потока
        if (start >= total) break;
        size_t end = min(start + chunk, total); // Конец диапазона

        // Асинхронный запуск лямбда-функции в отдельном потоке
        futures.emplace_back(
            async(launch::async, [&products, start, end, now]() {
                vector<Product> local;            // Локальный вектор для текущего потока
                for (size_t j = start; j < end; ++j) {
                    if (isExpired(products[j], now)) {
                        local.push_back(products[j]); // Добавляем просроченные
                    }
                }
                return local;                     // Возвращаем локальный результат
            })
        );
    }

    // Сборка общего результата из всех потоков
    vector<Product> expired;
    for (auto& fut : futures) {
        auto result = fut.get();                // Получаем результат из потока
        expired.insert(expired.end(), result.begin(), result.end()); // Добавляем в общий вектор
    }
    return expired;
}
