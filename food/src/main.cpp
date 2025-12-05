#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <clocale>
#include <fstream>
#include <thread>

#include "Product.hpp"
#include "Processing.hpp"
#include "Utils.hpp"

using namespace std;

int main() {

    size_t arraySize;
    cout << "Введите размер массива продуктов: ";
    cin >> arraySize;

    // Автоматическое определение рекомендуемого числа потоков
    size_t optimalThreads = thread::hardware_concurrency(); // Общее число логических ядер
    if (optimalThreads == 0) optimalThreads = 1;
    size_t defaultThreads = (optimalThreads > 1) ? optimalThreads / 2 : 1; // Чтобы избежать перегрузки

    cout << "Рекомендуемое число потоков (авто): " << defaultThreads << "\n";
    cout << "Введите количество потоков (<0 для авто): ";
    int input;
    cin >> input;
    size_t numThreads = (input < 0) ? defaultThreads : static_cast<size_t>(input);

    // Устанавливаем фиксированную дату проверки
    time_t now = getFixedCurrentDate();

    // Генерация данных и запись в файл
    vector<Product> products;
    if (arraySize > 0) {
        // Инициализация генератора случайных чисел
        default_random_engine rng(42);
        uniform_real_distribution<double> priceDist(10.0, 200.0);

        // Списки для генерации названий и производителей
        vector<string> names = {"Молоко", "Хлеб", "Сыр", "Яйца", "Сок"};
        vector<string> manufacturers = {"FoodCo", "FreshLtd", "Deluxe Foods", "Healthy Inc", "Local Farm"};

        // Генерация продуктов
        for (size_t i = 0; i < arraySize; ++i) {
            Product p;
            p.name = names[i % names.size()] + to_string(i + 1);
            p.price = priceDist(rng);
            p.manufacturer = manufacturers[i % manufacturers.size()];
            p.productionDate = randomDate(rng);
            p.shelfLifeDays = uniform_int_distribution<int>(1, 365)(rng);
            products.push_back(p);
        }

        // Сохранение все сгенерированные данные в файл
        ofstream outFile("generated_products.txt");
        if (outFile.is_open()) {
            outFile << "Сгенерировано " << products.size() << " продуктов:\n\n";
            for (const auto& p : products) {
                outFile << "Название: " << p.name
                        << " | Цена: " << p.price << " руб."
                        << " | Производитель: " << p.manufacturer
                        << " | Дата изготовления: " << p.productionDate
                        << " | Срок годности: " << p.shelfLifeDays << " дней\n";
            }
            outFile.close();
            cout << "\nДанные сохранены в 'generated_products.txt'\n";
        }
    }

    // Замер времени: однопоточная обработка
    auto start = chrono::high_resolution_clock::now();
    vector<Product> expiredSingle = findExpiredSingleThread(products, now);
    auto end = chrono::high_resolution_clock::now();
    auto timeSingle = chrono::duration_cast<chrono::microseconds>(end - start).count();

    // Замер времени: многопоточная обработка
    start = chrono::high_resolution_clock::now();
    vector<Product> expiredMulti = findExpiredMultiThread(products, numThreads, now);
    end = chrono::high_resolution_clock::now();
    auto timeMulti = chrono::duration_cast<chrono::microseconds>(end - start).count();

    cout << "\n========== РЕЗУЛЬТАТЫ ==========\n";
    cout << "Использовано потоков: " << numThreads << " (из " << thread::hardware_concurrency() << " доступных)\n";
    cout << "Время (однопоточно): " << timeSingle << " мкс\n";
    cout << "Время (многопоточно): " << timeMulti << " мкс\n";

    size_t count = expiredSingle.size();
    cout << "\nНайдено " << count << " просроченных продукт(ов).\n";

    // Ограниченный вывод списка
    const size_t MAX_TO_PRINT = 20;
    if (count == 0) {
        cout << "Нет просроченных продуктов.\n";
    } else if (count <= MAX_TO_PRINT) {
        cout << "\n--- Список ---\n";
        printProducts(expiredSingle);
    } else {
        cout << "Полный список сохранён в 'expired_products.txt'\n";
        cout << "В консоли — первые " << MAX_TO_PRINT << " записей:\n";
        vector<Product> preview(expiredSingle.begin(), expiredSingle.begin() + MAX_TO_PRINT);
        printProducts(preview);

        // Сохранение полного списка просроченных продуктов в отдельный файл
        ofstream expFile("expired_products.txt");
        if (expFile.is_open()) {
            for (const auto& p : expiredSingle) {
                expFile << p.name << " | " << p.price << " | " << p.manufacturer
                        << " | " << p.productionDate << " | " << p.shelfLifeDays << "\n";
            }
            expFile.close();
        }
    }

    return 0;
}
