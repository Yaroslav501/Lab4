#ifndef UTILS_HPP
#define UTILS_HPP

#include "Product.hpp"
#include <vector>
#include <string>
#include <random>

// Вывод списка продуктов
void printProducts(const std::vector<Product>& products);

// Генерация случайной даты
std::string randomDate(std::default_random_engine& rng);

// Создание фиксированной даты
time_t getFixedCurrentDate();

#endif // UTILS_HPP
