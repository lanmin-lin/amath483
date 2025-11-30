#include "ref_dgemv.hpp"
#include <stdexcept>

void dgemv(double a, const std::vector<std::vector<double>>& A,
           const std::vector<double>& x, double b,
           std::vector<double>& y)
{
    size_t m = A.size();
    if (m == 0) throw std::runtime_error("Matrix A has no rows.");
    size_t n = A[0].size();

    if (x.size() != n || y.size() != m)
        throw std::runtime_error("Size mismatch between A, x, y.");

    for (size_t i = 0; i < m; ++i) {
        double dot = 0.0;
        for (size_t j = 0; j < n; ++j) {
            dot += A[i][j] * x[j];
        }
        y[i] = a * dot + b * y[i];
    }
}
