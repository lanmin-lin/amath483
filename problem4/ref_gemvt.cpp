#include "ref_gemvt.hpp"
#include <stdexcept>

template <typename T>
void gemv(T a, const std::vector<std::vector<T>>& A,
               const std::vector<T>& x,
          T b, std::vector<T>& y) {
    size_t m = A.size();
    if (m == 0) throw std::runtime_error("gemv: A is empty");
    size_t n = A[0].size();

    if (x.size() != n || y.size() != m)
        throw std::runtime_error("gemv: size mismatch");

    for (size_t i = 0; i < m; ++i) {
        T dot = 0;
        for (size_t j = 0; j < n; ++j)
            dot += A[i][j] * x[j];
        y[i] = a * dot + b * y[i];
    }
}

template void gemv<double>(double, const std::vector<std::vector<double>>&, const std::vector<double>&, double, std::vector<double>&);
