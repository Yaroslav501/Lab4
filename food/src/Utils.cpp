#include "Utils.hpp"
#include <iostream>
#include <ctime>
#include <cstdio>
#include <random>
#include <vector>

using namespace std;

// Выводит список продуктов в читаемом формате
void printProducts(const vector<Product>& products) {
    for (const auto& p : products) {
        cout << "  Название: " << p.name
             << " | Цена: " << p.price << " руб."
             << " | Производитель: " << p.manufacturer
             << " | Дата изготовления: " << p.productionDate
             << " | Срок годности: " << p.shelfLifeDays << " дней\n";
    }
}

// Генерирует случайную дату с уклоном в 2025 год
string randomDate(default_random_engine& rng) {
    // Определяем возможные годы и их вероятности
    vector<int> years = {2020, 2021, 2022, 2023, 2024, 2025};
    vector<double> weights = {0.06, 0.06, 0.06, 0.06, 0.06, 0.70};

    // Создаём дискретное распределение на основе весов
    discrete_distribution<size_t> yearDist(weights.begin(), weights.end());
    int year = years[yearDist(rng)];

    // Генерируем случайный месяц и день
    uniform_int_distribution<int> monthDist(1, 12);
    uniform_int_distribution<int> dayDist(1, 28);

    int m = monthDist(rng);
    int d = dayDist(rng);

    // Форматируем дату
    char buf[11];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d", year, m, d);
    return string(buf);
}

// Возвращает фиксированную дату
time_t getFixedCurrentDate() {
    tm testDate = {};
    testDate.tm_year = 2025 - 1900;
    testDate.tm_mon = 12 - 1;
    testDate.tm_mday = 1;
    testDate.tm_hour = 0;
    testDate.tm_min = 0;
    testDate.tm_sec = 0;
    testDate.tm_isdst = -1;
    return mktime(&testDate);
}
