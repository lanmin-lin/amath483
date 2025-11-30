#include <iostream>
#include <fstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <cmath>
#include <fftw3.h>
#include <chrono>
#include <cuda.h>
#include <cuda_runtime.h>
#include <cufft.h>

__global__ void kernel_scale_copy(cufftDoubleComplex *src, cufftDoubleComplex *dst, int total, double factor) {
    int tid = blockIdx.x * blockDim.x + threadIdx.x;
    if (tid < total) {
        dst[tid].x = factor * src[tid].x;
        dst[tid].y = factor * src[tid].y;
    }
}

__global__ void kernel_scale_apply(cufftDoubleComplex *arr, int total, double *factors) {
    int tid = blockIdx.x * blockDim.x + threadIdx.x;
    if (tid < total) {
        arr[tid].x *= factors[tid];
        arr[tid].y *= factors[tid];
    }
}

void run_fft_benchmark(int grid_size, int trials, std::ofstream& output) {
    double mean_gpu = 0.0;
    double mean_cpu = 0.0;

    int size = grid_size;
    int dim = size * size * size;

    double ops = 3 * size * size * size * log(size);
    ops = ops * 8 + 9 * size * size * size;

    output << size << ", " << ops << ", ";

    for(int iter = 0; iter < trials; ++iter) {
        double L = 1.0, dx = L / size;

        std::vector<double> posX(dim), posY(dim), posZ(dim);
        double center = size * dx / 2.0;

        for (int ix = 0; ix < size; ix++) {
            for (int iy = 0; iy < size; iy++) {
                for (int iz = 0; iz < size; iz++) {
                    int id = iz + size * (iy + size * ix);
                    posX[id] = dx * ix - center;
                    posY[id] = dx * iy - center;
                    posZ[id] = dx * iz - center;
                }
            }
        }

        cufftDoubleReal *gpu_pos;
        cudaMalloc((void**)&gpu_pos, 3 * dim * sizeof(cufftDoubleReal));
        cudaMemcpy(gpu_pos, posX.data(), dim * sizeof(cufftDoubleReal), cudaMemcpyHostToDevice);
        cudaMemcpy(gpu_pos + dim, posY.data(), dim * sizeof(cufftDoubleReal), cudaMemcpyHostToDevice);
        cudaMemcpy(gpu_pos + 2 * dim, posZ.data(), dim * sizeof(cufftDoubleReal), cudaMemcpyHostToDevice);

        std::vector<double> freqX(dim), freqY(dim), freqZ(dim);
        std::vector<double> tempX(size), tempY(size), tempZ(size);

        double PI = 3.14159265359;
        for (int i = 0; i < size / 2; ++i) {
            tempX[i] = tempY[i] = tempZ[i] = 2.0 * PI * i;
            tempX[size - i - 1] = tempY[size - i - 1] = tempZ[size - i - 1] = -2.0 * PI * (i + 1);
        }

        for (int ix = 0; ix < size; ix++) {
            for (int iy = 0; iy < size; iy++) {
                for (int iz = 0; iz < size; iz++) {
                    int id = iz + size * (iy + size * ix);
                    freqX[id] = tempX[ix];
                    freqY[id] = tempY[iy];
                    freqZ[id] = tempZ[iz];
                }
            }
        }

        cufftDoubleReal *gpu_freq;
        cudaMalloc((void**)&gpu_freq, 3 * dim * sizeof(cufftDoubleReal));
        cudaMemcpy(gpu_freq, freqX.data(), dim * sizeof(cufftDoubleReal), cudaMemcpyHostToDevice);
        cudaMemcpy(gpu_freq + dim, freqY.data(), dim * sizeof(cufftDoubleReal), cudaMemcpyHostToDevice);
        cudaMemcpy(gpu_freq + 2 * dim, freqZ.data(), dim * sizeof(cufftDoubleReal), cudaMemcpyHostToDevice);

        std::vector<std::complex<double>> wave(dim);
        for (int i = 0; i < dim; ++i) {
            wave[i] = std::exp(std::complex<double>(0.0, posX[i] * freqX[i] + posY[i] * freqY[i] + posZ[i] * freqZ[i]));
        }

        double norm = 0.0;
        for (auto& w : wave) norm += std::norm(w);
        norm = std::sqrt(norm);
        for (auto& w : wave) w /= norm;

        std::vector<std::complex<double>> gradX(dim), gradY(dim), gradZ(dim);
        for (int i = 0; i < dim; ++i) {
            gradX[i] = std::complex<double>(0.0, freqX[i]) * wave[i] / double(dim);
            gradY[i] = std::complex<double>(0.0, freqY[i]) * wave[i] / double(dim);
            gradZ[i] = std::complex<double>(0.0, freqZ[i]) * wave[i] / double(dim);
        }

        cufftDoubleComplex *dev_wave, *dev_temp, *dev_dx, *dev_dy, *dev_dz;
        cudaMalloc((void**)&dev_wave, sizeof(cufftDoubleComplex) * dim);
        cudaMalloc((void**)&dev_temp, sizeof(cufftDoubleComplex) * dim);
        cudaMalloc((void**)&dev_dx, sizeof(cufftDoubleComplex) * dim);
        cudaMalloc((void**)&dev_dy, sizeof(cufftDoubleComplex) * dim);
        cudaMalloc((void**)&dev_dz, sizeof(cufftDoubleComplex) * dim);

        cufftHandle fft_fwd, fft_bwd;
        cufftPlan3d(&fft_fwd, size, size, size, CUFFT_Z2Z);
        cufftPlan3d(&fft_bwd, size, size, size, CUFFT_Z2Z);

        cudaMemcpy(dev_wave, wave.data(), sizeof(cufftDoubleComplex) * dim, cudaMemcpyHostToDevice);

        int threads = 512;
        int blocks = (dim + threads - 1) / threads;

        cudaEvent_t t_start, t_end;
        cudaEventCreate(&t_start);
        cudaEventCreate(&t_end);
        cudaEventRecord(t_start);

        cufftExecZ2Z(fft_fwd, dev_wave, dev_wave, CUFFT_FORWARD);

        kernel_scale_copy<<<blocks, threads>>>(dev_wave, dev_temp, dim, 1.0 / dim);
        kernel_scale_apply<<<blocks, threads>>>(dev_temp, dim, gpu_freq);
        cufftExecZ2Z(fft_bwd, dev_temp, dev_temp, CUFFT_INVERSE);
        kernel_scale_copy<<<blocks, threads>>>(dev_temp, dev_dx, dim, 1.0 / dim);

        kernel_scale_copy<<<blocks, threads>>>(dev_wave, dev_temp, dim, 1.0 / dim);
        kernel_scale_apply<<<blocks, threads>>>(dev_temp, dim, gpu_freq + dim);
        cufftExecZ2Z(fft_bwd, dev_temp, dev_temp, CUFFT_INVERSE);
        kernel_scale_copy<<<blocks, threads>>>(dev_temp, dev_dy, dim, 1.0 / dim);

        kernel_scale_copy<<<blocks, threads>>>(dev_wave, dev_temp, dim, 1.0 / dim);
        kernel_scale_apply<<<blocks, threads>>>(dev_temp, dim, gpu_freq + 2 * dim);
        cufftExecZ2Z(fft_bwd, dev_temp, dev_temp, CUFFT_INVERSE);
        kernel_scale_copy<<<blocks, threads>>>(dev_temp, dev_dz, dim, 1.0 / dim);

        cudaEventRecord(t_end);
        cudaEventSynchronize(t_end);

        float time_ms;
        cudaEventElapsedTime(&time_ms, t_start, t_end);

        std::cout << "GPU Time: " << time_ms << " ms\n";
        std::cout << "GPU FLOPs: " << (1000. * ops / time_ms) << std::endl;
        mean_gpu += time_ms;

        std::vector<std::complex<double>> h_dx(dim), h_dy(dim), h_dz(dim);
        cudaMemcpy(h_dx.data(), dev_dx, sizeof(cufftDoubleComplex) * dim, cudaMemcpyDeviceToHost);
        cudaMemcpy(h_dy.data(), dev_dy, sizeof(cufftDoubleComplex) * dim, cudaMemcpyDeviceToHost);
        cudaMemcpy(h_dz.data(), dev_dz, sizeof(cufftDoubleComplex) * dim, cudaMemcpyDeviceToHost);

        cudaEventDestroy(t_start);
        cudaEventDestroy(t_end);
        cudaFree(gpu_pos);
        cudaFree(gpu_freq);
        cudaFree(dev_wave);
        cudaFree(dev_temp);
        cudaFree(dev_dx);
        cudaFree(dev_dy);
        cudaFree(dev_dz);
    }

    mean_gpu /= trials;
    mean_cpu /= trials;
    output << mean_gpu / 1000. << ", " << 1000. * ops / mean_gpu << ", " << mean_cpu << ", " << ops / mean_cpu << std::endl;
}

int main() {
    std::ofstream out_file("./artifacts/p3-results.csv");
    out_file << "n, complexity, GPU Time (s), GPU FLOPs, CPU Time (s), CPU FLOPs\n";
    int runs = 5;
    for (int size = 16; size <= 256; size *= 2) {
        run_fft_benchmark(size, runs, out_file);
    }
    out_file.close();
    return 0;
}
