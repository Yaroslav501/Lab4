#ifndef PROCESSING_HPP
#define PROCESSING_HPP

#include "Product.hpp"
#include <vector>
#include <cstddef>

std::vector<Product> findExpiredSingleThread(const std::vector<Product>& products, time_t now);
std::vector<Product> findExpiredMultiThread(const std::vector<Product>& products, size_t numThreads, time_t now);

#endif // PROCESSING_HPP
