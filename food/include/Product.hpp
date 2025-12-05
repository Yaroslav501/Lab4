#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <string>

struct Product {
    std::string name;
    double price;
    std::string manufacturer;
    std::string productionDate;
    int shelfLifeDays;
};

bool operator==(const Product& a, const Product& b);

// Преобразует строку в time_t
time_t stringToDate(const std::string& dateStr);

// Проверяет, просрочен ли продукт на заданную дату
bool isExpired(const Product& p, time_t currentDate);

#endif // PRODUCT_HPP
