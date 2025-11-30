#include <iostream>
#include <cmath>
#include <thread>
#include <vector>
#include <chrono>
#include <mutex>
#include <numeric>

std::mutex mtx; 

double f(double x)
{
    return log(x) - (1 / 8) * pow(x, 2);
}

void riemannSum(double& result, double a, double b, int n) 
{
    double sum = 0.0;
    double dx = (b - a) / n;
    for (int i = 0; i < n; i += 1) {
        double x = a + i * dx;
        double fx = f(x);
        sum += std::sqrt(1.0 + fx * fx) * dx;
    }
    result = sum;
}

double calculateLength(double a, double b, int n, int num_threads) 
{
    std::vector<std::thread> threads;
    std::vector<double> partial_sums(num_threads, 0.0);

    double segment = (b - a) / num_threads;
    for (int i = 0; i < num_threads; i++) {
        double start = a + i * segment;
        double end = start + segment;
        threads.emplace_back(riemannSum, std::ref(partial_sums[i]), start, end, n / num_threads);
    }

    for (auto& thread : threads) {
        thread.join();
    }

    double total_length = 0.0;
    for (int i = 0; i < num_threads; ++i) {
        total_length += partial_sums[i];
    }

    return total_length;
}


int main() {
    double a = 1.0; 
    double b = 6.0; 
    int num_partitions = 1e8; 
    int num_threads = 2; 
    long double elapsed_time;

    auto start = std::chrono::high_resolution_clock::now();

    double length = calculateLength(a, b, num_partitions, num_threads);

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Length of the function on the interval: " << length << std::endl;
    std::cout << "Execution time with " << num_threads << " thread(s): " << elapsed.count() << " seconds" << std::endl;

    // Part (c): Plot strong scaling efficiency
    elapsed_time = 0.L;
    std::vector<int> num_threads_list = {1, 2, 4, 8, 16};

    for (int threads : num_threads_list) {
        elapsed_time = 0.L;
        auto start = std::chrono::high_resolution_clock::now();
        double length = calculateLength(a, b, num_partitions, threads);
        auto stop = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start);
        elapsed_time += (duration.count() * 1.e-9);

        freopen("output_problem1c.txt", "a", stdout);
        std::cout << "Thread: " << threads << std::endl;
        std::cout << "Strong Scaling Efficiency: " << elapsed_time << " seconds / thread counts" << std::endl;
    }

    // Part (d): Plot the logarithm of the numerical error

    for (int n = 10; n <= 1.e6; n *= 10) {
        double calculate = calculateLength(a, b, n, num_threads);
        double actual = 35/8 + log(6);
        double error = std::abs(calculate - actual);

        freopen("output_problem1d.txt", "a", stdout);
        std::cout << "Partition Points: " << n << std::endl;
        std::cout << "Numeric Error: " << error << std::endl;
    }

    return 0;
}