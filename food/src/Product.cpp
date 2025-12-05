#include "Product.hpp"
#include <ctime>
#include <cstdio>
#include <cmath>

using namespace std;

// Оператор сравнения для корректного сравнения векторов Product
bool operator==(const Product& a, const Product& b) {
    return a.name == b.name &&
           a.price == b.price &&
           a.manufacturer == b.manufacturer &&
           a.productionDate == b.productionDate &&
           a.shelfLifeDays == b.shelfLifeDays;
}

// Преобразует строку в time_t
time_t stringToDate(const string& dateStr) {
    tm t = {};
    If (sscanf(dateStr.c_str(), "%d-%d-%d", &t.tm_year, &t.tm_mon, &t.tm_mday) != 3) {
        return -1;
    }
    t.tm_year -= 1900;
    t.tm_mon -= 1;
    t.tm_isdst = -1;  // Неизвестно, летнее ли время
    return mktime(&t);
}

// Проверяет, просрочен ли продукт на заданную дату
bool isExpired(const Product& p, time_t currentDate) {
    // Преобразуем дату изготовления в time_t
    time_t prodDate = stringToDate(p.productionDate);
    if (prodDate == -1) return false;

    // Вычисляем дату окончания срока годности (в секундах)
    time_t expiryDate = prodDate + static_cast<time_t>(p.shelfLifeDays) * 24 * 60 * 60;
    bool expired = currentDate > expiryDate; // Основная логика проверки

    // Искусственная вычислительная нагрузка
    volatile double x = p.price;
    volatile double result = 0.0;

    for (int i = 0; i < 500; ++i) {
        result += sqrt(x + i) * sin(i * 0.1);
        result *= 0.999;
    }

    // Заглушка
    if (result < -1e10) {
        return !expired;
    }

    return expired;
}
