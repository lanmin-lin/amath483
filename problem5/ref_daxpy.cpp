#include "ref_daxpy.hpp"
#include <stdexcept>

void daxpy(double a, const std::vector<double>& x, std::vector<double>& y)
{
    if (x.size() != y.size())
        throw std::runtime_error("daxpy error: x and y must have the same size.");

    for (std::size_t i = 0; i < x.size(); ++i)
        y[i] += a * x[i];
}
