#include "ref_dgemm.hpp"
#include <stdexcept>

void dgemm(double a, const std::vector<std::vector<double>>& A,
           const std::vector<std::vector<double>>& B,
           double b, std::vector<std::vector<double>>& C)
{
    size_t m = A.size();
    size_t p = A[0].size();
    size_t n = B[0].size();

    if (B.size() != p || C.size() != m || C[0].size() != n)
        throw std::runtime_error("Matrix dimensions do not match.");

    for (size_t i = 0; i < m; ++i) {
        for (size_t j = 0; j < n; ++j) {
            double sum = 0.0;
            for (size_t k = 0; k < p; ++k)
                sum += A[i][k] * B[k][j];
            C[i][j] = a * sum + b * C[i][j];
        }
    }
}
