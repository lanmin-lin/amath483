#ifndef REFBLAS_HPP
#define REFBLAS_HPP

#include <vector>

// ========= Level 1 =========
void daxpy(double a, const std::vector<double>& x, std::vector<double>& y);

// ========= Level 2 =========
void dgemv(double a,
           const std::vector<std::vector<double>>& A,
           const std::vector<double>& x,
           double b,
           std::vector<double>& y);

// ========= Level 3 =========
void dgemm(double a,
           const std::vector<std::vector<double>>& A,
           const std::vector<std::vector<double>>& B,
           double b,
           std::vector<std::vector<double>>& C);

#endif
