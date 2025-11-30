#include "ref_axpyt.hpp"
#include <stdexcept>

template <typename T>
void axpy(T a, const std::vector<T>& x, std::vector<T>& y) {
    if (x.size() != y.size()) throw std::runtime_error("axpy: size mismatch");
    for (size_t i = 0; i < x.size(); ++i)
        y[i] += a * x[i];
}

template void axpy<double>(double, const std::vector<double>&, std::vector<double>&);
