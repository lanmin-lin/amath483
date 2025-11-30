#include "ref_dgemv.hpp"
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>

void fill_random(std::vector<double>& v) {
    static std::mt19937 gen(42);
    std::uniform_real_distribution<> dist(1.0, 10.0);
    for (auto& val : v) {
        val = dist(gen);
    }
}

void fill_random_matrix(std::vector<std::vector<double>>& A) {
    static std::mt19937 gen(42);
    std::uniform_real_distribution<> dist(1.0, 10.0);
    for (auto& row : A)
        for (auto& val : row)
            val = dist(gen);
}

int main() {
    const int n_start = 2;
    const int n_end = 512;
    const int n_step = 2;
    const int ntrial = 10;
    const int repeat = 100;

    std::ofstream file("dgemv_perf.csv");
    file << "n,FLOPs/sec\n";

    for (int n = n_start; n <= n_end; n += n_step) {
        double total_flops = 0.0;

        for (int t = 0; t < ntrial; ++t) {
            std::vector<std::vector<double>> A(n, std::vector<double>(n));
            std::vector<double> x(n), y(n);
            fill_random_matrix(A);
            fill_random(x);
            fill_random(y);

            double a = 2.0, b = 1.0;

            dgemv(a, A, x, b, y); // warmup

            auto start = std::chrono::high_resolution_clock::now();
            for (int r = 0; r < repeat; ++r)
                dgemv(a, A, x, b, y);
            auto end = std::chrono::high_resolution_clock::now();

            std::chrono::duration<double> elapsed = end - start;
            double avg_time = elapsed.count() / repeat;

            double flops = (2.0 * n * n) / avg_time;  // A*x = n mults + n adds per row, m rows
            total_flops += flops;
        }

        double avg_flops = total_flops / ntrial;
        file << n << "," << avg_flops << "\n";
    }

    file.close();
    return 0;
}
