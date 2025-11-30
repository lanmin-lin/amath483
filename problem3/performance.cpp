#include "ref_dgemm.hpp"
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>

void fill_random_matrix(std::vector<std::vector<double>>& M) {
    static std::mt19937 gen(42);
    std::uniform_real_distribution<> dist(1.0, 10.0);
    for (auto& row : M)
        for (auto& val : row)
            val = dist(gen);
}

int main() {
    const int n_start = 2;
    const int n_end = 512;
    const int n_step = 2;
    const int ntrial = 10;
    const int repeat = 10;

    std::ofstream file("dgemm_perf.csv");
    file << "n,FLOPs/sec\n";

    for (int n = n_start; n <= n_end; n += n_step) {
        double total_flops = 0.0;

        for (int t = 0; t < ntrial; ++t) {
            std::vector<std::vector<double>> A(n, std::vector<double>(n));
            std::vector<std::vector<double>> B(n, std::vector<double>(n));
            std::vector<std::vector<double>> C(n, std::vector<double>(n));

            fill_random_matrix(A);
            fill_random_matrix(B);
            fill_random_matrix(C);

            double a = 2.0, b = 1.0;

            dgemm(a, A, B, b, C); // warmup

            auto start = std::chrono::high_resolution_clock::now();
            for (int r = 0; r < repeat; ++r)
                dgemm(a, A, B, b, C);
            auto end = std::chrono::high_resolution_clock::now();

            std::chrono::duration<double> elapsed = end - start;
            double avg_time = elapsed.count() / repeat;

            double flops = (2.0 * n * n * n) / avg_time;  // 2n^3 FLOPs
            total_flops += flops;
        }

        double avg_flops = total_flops / ntrial;
        file << n << "," << avg_flops << "\n";
    }

    file.close();
    return 0;
}
