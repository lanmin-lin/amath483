#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <cstdio>
#include <iomanip>
#include "ref_daxpy.hpp"

void measurePerformanceTime(int size, int nTrials) {
    long double elapsed_time = 0.L;
    long double avg_time;
    double flops;

    std::vector<double> x(size);
    std::vector<double> y(size);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(-100.0, 100.0);

    double a = dis(gen);

    for (int i = 0; i < size; i++) {
        x[i] = dis(gen);
        y[i] = dis(gen);
    }

    std::vector<double> y_orig = y;  

    for (int t = 0; t < nTrials; t++) {
        y = y_orig;  
        auto start = std::chrono::high_resolution_clock::now();
        daxpy(a, x, y);
        auto stop = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start);
        elapsed_time += (duration.count() * 1.e-9);
    }

    avg_time = elapsed_time / static_cast<long double>(nTrials);
    flops = 2.0 * size * nTrials / elapsed_time;

    freopen("test_daxpy.txt", "a", stdout);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "n: " << size << std::endl;
    std::cout << "Performance Time: " << flops << " flop count / time (seconds)" << std::endl;
}

int main()
{
    freopen("test_daxpy.txt", "w", stdout); 
    for (int size = 2; size <= 512; size *= 2) {
        int nTrials = (size < 64) ? 1000 : 5; 
        measurePerformanceTime(size, nTrials);
    }
    return 0;
}
