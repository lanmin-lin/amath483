#include <iostream>
#include <vector>
#include "refBLAS.hpp"

int main() {
    // Test daxpy
    std::vector<double> x = {1.0, 2.0, 3.0};
    std::vector<double> y = {4.0, 5.0, 6.0};

    daxpy(2.0, x, y);  // y ← 2x + y

    std::cout << "Result of daxpy:\n";
    for (double val : y)
        std::cout << val << " ";
    std::cout << std::endl;

    // Test dgemm
    std::vector<std::vector<double>> A = {
        {1, 2}, {3, 4}
    };
    std::vector<std::vector<double>> B = {
        {5, 6}, {7, 8}
    };
    std::vector<std::vector<double>> C = {
        {0, 0}, {0, 0}
    };

    dgemm(1.0, A, B, 0.0, C);  // C ← AB

    std::cout << "Result of dgemm:\n";
    for (const auto& row : C) {
        for (double val : row)
            std::cout << val << " ";
        std::cout << std::endl;
    }

    return 0;
}
