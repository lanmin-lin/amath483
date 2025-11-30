// bandwidth_test.cpp

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cuda_runtime.h>


static double measure_bandwidth(void* dst, void* src, size_t bytes,
                                cudaMemcpyKind kind,
                                int trials, int count) {
    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);

    // warm‑up
    cudaMemcpy(dst, src, bytes, kind);
    cudaDeviceSynchronize();

    float totalMs = 0.f;
    for (int t = 0; t < trials; ++t) {
        cudaEventRecord(start);
        for (int i = 0; i < count; ++i) {
            cudaMemcpy(dst, src, bytes, kind);
        }
        cudaEventRecord(stop);
        cudaEventSynchronize(stop);

        float ms;
        cudaEventElapsedTime(&ms, start, stop);
        totalMs += ms;
    }

    cudaEventDestroy(start);
    cudaEventDestroy(stop);

    double avgMs = totalMs / trials;            
    return double(bytes) * count / (avgMs * 1e-3); 
}

int main() {
    const size_t MAX_SIZE     = 2ULL << 30;     
    const size_t TARGET_BYTES = 100ULL << 20;   
    const int    TRIALS       = 5;
    const int    MAX_COUNT    = 10000;          


    void* h_buf = nullptr;
    void* d_buf = nullptr;
    if (cudaHostAlloc(&h_buf, MAX_SIZE, cudaHostAllocDefault) != cudaSuccess) {
        std::cerr << "Error: cudaHostAlloc failed\n";
        return 1;
    }
    if (cudaMalloc(&d_buf, MAX_SIZE) != cudaSuccess) {
        std::cerr << "Error: cudaMalloc failed\n";
        cudaFreeHost(h_buf);
        return 1;
    }

    std::ofstream csv("bandwidth.csv");
    if (!csv.is_open()) {
        std::cerr << "Error: cannot open bandwidth.csv for writing\n";
        cudaFree(d_buf);
        cudaFreeHost(h_buf);
        return 1;
    }
    csv << "size,bandwidth_h2d,bandwidth_d2h\n"
        << std::fixed << std::setprecision(0);

    std::cout << "Measuring Host<->GPU bandwidth from 1 B to 2 GB...\n";


    for (size_t sz = 1; sz <= MAX_SIZE; sz <<= 1) {

        int count = int(TARGET_BYTES / sz);
        if (count < 1)            count = 1;
        else if (count > MAX_COUNT) count = MAX_COUNT;

        // Host -> Device
        double bw_h2d = measure_bandwidth(d_buf, h_buf, sz,
                                           cudaMemcpyHostToDevice,
                                           TRIALS, count);
        // Device -> Host
        double bw_d2h = measure_bandwidth(h_buf, d_buf, sz,
                                           cudaMemcpyDeviceToHost,
                                           TRIALS, count);


        csv << sz << ',' << bw_h2d << ',' << bw_d2h << '\n';

        std::cout
          << "Size " << std::setw(6) << (sz>>20) << " MiB : "
          << "H2D " << std::setw(6) << std::setprecision(2) << (bw_h2d/1e9) << " GB/s, "
          << "D2H " << std::setw(6) << std::setprecision(2) << (bw_d2h/1e9) << " GB/s\n";
    }

    csv.close();
    cudaFree(d_buf);
    cudaFreeHost(h_buf);

    std::cout << "Done. Results saved to bandwidth.csv\n";
    return 0;
}
