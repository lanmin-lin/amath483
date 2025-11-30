// benchmark_blascuda.cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <iomanip>
#include <chrono>
#include <cblas.h>
#include <cuda_runtime.h>
#include <cublas_v2.h>


double getTimeSec() {
    using Clock = std::chrono::high_resolution_clock;
    static const auto t_start = Clock::now();
    return std::chrono::duration<double>(Clock::now() - t_start).count();
}


template<typename Func>
double avgTimeCPU(Func&& fun, int repeats = 3) {
    double total = 0.0;
    for (int i = 0; i < repeats; ++i) {
        double t0 = getTimeSec();
        fun();
        total += getTimeSec() - t0;
    }
    return total / repeats;
}


template<typename Func>
double avgTimeGPU(Func&& fun, int repeats = 3) {
    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);

    float ms_total = 0.0f;
    for (int i = 0; i < repeats; ++i) {
        cudaEventRecord(start);
        fun();
        cudaEventRecord(stop);
        cudaEventSynchronize(stop);
        float ms = 0.0f;
        cudaEventElapsedTime(&ms, start, stop);
        ms_total += ms;
    }

    cudaEventDestroy(start);
    cudaEventDestroy(stop);

    return (ms_total / repeats) * 1e-3;
}

int main() {
    const int minN   = 2;
    const int maxN   = 16384;
    const int trials = 3;
    const double alpha = 1.0;
    const double beta  = 0.0;

    std::mt19937_64 engine(42);
    std::uniform_real_distribution<double> dist(-0.5, 0.5);


    std::ofstream ofs("benchmark_results.csv");
    if (!ofs) {
        std::cerr << "Error: cannot benchmark_results.csv\n";
        return 1;
    }
    ofs << "N,GFLOPS_CPU,GFLOPS_GPU\n";
    ofs << std::scientific << std::setprecision(6);


    cublasHandle_t handle;
    if (cublasCreate(&handle) != CUBLAS_STATUS_SUCCESS) {
        std::cerr << "Error: cuBLAS fail\n";
        return 1;
    }

    std::cout << "Starting benchmark (n = 2 … 16384, trials = " << trials << ") …\n";

    for (int N = minN; N <= maxN; N <<= 1) {
        size_t bytes = static_cast<size_t>(N) * N * sizeof(double);


        std::vector<double> A(N*N), B(N*N), C(N*N, 0.0);
        for (auto &v : A) v = dist(engine);
        for (auto &v : B) v = dist(engine);

 
        double t_cpu = avgTimeCPU([&]() {
            cblas_dgemm(
                CblasColMajor, CblasNoTrans, CblasNoTrans,
                N, N, N,
                alpha,
                A.data(), N,
                B.data(), N,
                beta,
                C.data(), N
            );
        }, trials);
        double perf_cpu = 2.0 * N * N * N / t_cpu * 1e-9; 

        double *dA = nullptr, *dB = nullptr, *dC = nullptr;
        cudaMalloc(&dA, bytes);
        cudaMalloc(&dB, bytes);
        cudaMalloc(&dC, bytes);

        cudaMemcpy(dA, A.data(), bytes, cudaMemcpyHostToDevice);
        cudaMemcpy(dB, B.data(), bytes, cudaMemcpyHostToDevice);
        cudaMemset(dC, 0, bytes);

        double t_gpu = avgTimeGPU([&]() {
            cublasDgemm(
                handle,
                CUBLAS_OP_N, CUBLAS_OP_N,
                N, N, N,
                &alpha,
                dA, N,
                dB, N,
                &beta,
                dC, N
            );
        }, trials);
        double perf_gpu = 2.0 * N * N * N / t_gpu * 1e-9;  


        ofs << N << "," << perf_cpu << "," << perf_gpu << "\n";
        std::cout 
            << " N=" << std::setw(6) << N
            << " | CPU=" << std::setw(8) << perf_cpu << " GF/s"
            << " | GPU=" << std::setw(8) << perf_gpu << " GF/s\n";

        cudaFree(dA);
        cudaFree(dB);
        cudaFree(dC);
    }

    cublasDestroy(handle);
    ofs.close();
    std::cout << "Done. results keep in benchmark_results.csv\n";

    return 0;
}
