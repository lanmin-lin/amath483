#include <iostream>
#include <vector>       // Add this
#include <stdexcept>    // And this
#include "ref_daxpy.hpp"

void daxpy(double a, const std::vector<double> &x, std::vector<double> &y)
{
    if (x.size() != y.size()) {
        throw std::invalid_argument("Vectors must be of equal length.");
    }
    auto n = x.size();
    for (std::size_t i = 0; i < n; i++) {
        y[i] += a * x[i];
    }
}
