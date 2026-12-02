#include "Statistics.hpp"
#include <cmath>

Statistics calculateStatistics(const std::vector<std::uint64_t>& values,
    std::size_t begin, std::size_t end) {
    Statistics result;
    if (begin >= end) {
        return result;
    }

    result.count = end - begin;
    result.minimum = values[begin];
    result.maximum = values[begin];
    for (std::size_t i = begin; i < end; ++i) {
        result.total += values[i];
        if (values[i] < result.minimum) {
            result.minimum = values[i];
        }
        if (values[i] > result.maximum) {
            result.maximum = values[i];
        }
    }
    result.average = static_cast<double>(result.total) / result.count;

    double squaredDifferences = 0.0;
    for (std::size_t i = begin; i < end; ++i) {
        double difference = static_cast<double>(values[i]) - result.average;
        squaredDifferences += difference * difference;
    }
    if (result.count > 1) {
        result.deviation = std::sqrt(squaredDifferences / (result.count - 1));
    }
    return result;
}
