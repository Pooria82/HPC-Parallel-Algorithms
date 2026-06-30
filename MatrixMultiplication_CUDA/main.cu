#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>

using namespace std;
using namespace std::chrono;

// CUDA Kernel for Matrix Multiplication
__global__ void multiplyKernel(const double* A, const double* B, double* C, int n, int m, int k) {
    // Calculate global row and column indices for the current thread
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    // Boundary check
    if (row < n && col < k) {
        double sum = 0.0;
        // Compute dot product of A's row and B's column
        for (int l = 0; l < m; l++) {
            sum += A[row * m + l] * B[l * k + col];
        }
        C[row * k + col] = sum;
    }
}

// Function to multiply matrices sequentially on CPU for baseline comparison
void multiplySequential(const double* A, const double* B, double* C, int n, int m, int k) {
    for (int i = 0; i < n * k; i++) C[i] = 0.0;
    
    // Optimized loop order (i-l-j) for CPU cache locality
    for (int i = 0; i < n; i++) {
        for (int l = 0; l < m; l++) {
            double a_il = A[i * m + l];
            for (int j = 0; j < k; j++) {
                C[i * k + j] += a_il * B[l * k + j];
            }
        }
    }
}

int main() {
    // Matrix dimensions
    int n = 1500;
    int m = 2000;
    int k = 1800;

    cout << "============================================" << endl;
    cout << "Matrix Multiplication Benchmark (CUDA)" << endl;
    cout << "Matrix A: " << n << " x " << m << endl;
    cout << "Matrix B: " << m << " x " << k << endl;
    cout << "Matrix C: " << n << " x " << k << endl;
    cout << "============================================" << endl;

    size_t size_A = n * m * sizeof(double);
    size_t size_B = m * k * sizeof(double);
    size_t size_C = n * k * sizeof(double);

    // Allocate host memory (Flat 1D arrays)
    double* h_A = new double[n * m];
    double* h_B = new double[m * k];
    double* h_C_cpu = new double[n * k];
    double* h_C_gpu = new double[n * k];

    // Initialize matrices with random double values
    mt19937_64 rng(42); 
    uniform_real_distribution<double> dist(0.0, 1.0);

    for (int i = 0; i < n * m; i++) h_A[i] = dist(rng);
    for (int i = 0; i < m * k; i++) h_B[i] = dist(rng);

    // Benchmark CPU Serial Execution
    cout << "Running Serial CPU calculation..." << endl;
    auto start_cpu = high_resolution_clock::now();
    
    multiplySequential(h_A, h_B, h_C_cpu, n, m, k);
    
    auto end_cpu = high_resolution_clock::now();
    duration<double> cpu_duration = end_cpu - start_cpu;
    double serial_time = cpu_duration.count();
    cout << "CPU Time (Serial): " << serial_time << " seconds" << endl;
    cout << "============================================" << endl;

    // Allocate device memory
    double *d_A, *d_B, *d_C;
    cudaMalloc((void**)&d_A, size_A);
    cudaMalloc((void**)&d_B, size_B);
    cudaMalloc((void**)&d_C, size_C);

    // Copy data from host to device
    cudaMemcpy(d_A, h_A, size_A, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, h_B, size_B, cudaMemcpyHostToDevice);

    // Define Grid and Block dimensions
    // We use a 16x16 block size (256 threads per block) which is a multiple of warp size (32)
    dim3 blockDim(16, 16);
    // Grid size ensures enough blocks cover the entire C matrix (n x k)
    dim3 gridDim((k + blockDim.x - 1) / blockDim.x, (n + blockDim.y - 1) / blockDim.y);

    cout << "CUDA Configuration:" << endl;
    cout << "Block Size: (" << blockDim.x << ", " << blockDim.y << ")" << endl;
    cout << "Grid Size: (" << gridDim.x << ", " << gridDim.y << ")" << endl;
    cout << "Running Parallel CUDA calculation..." << endl;

    // Benchmark GPU Parallel Execution
    // Create CUDA events for precise timing
    cudaEvent_t start_gpu, stop_gpu;
    cudaEventCreate(&start_gpu);
    cudaEventCreate(&stop_gpu);

    cudaEventRecord(start_gpu);
    
    multiplyKernel<<<gridDim, blockDim>>>(d_A, d_B, d_C, n, m, k);
    cudaDeviceSynchronize(); // Wait for GPU to finish
    
    cudaEventRecord(stop_gpu);
    cudaEventSynchronize(stop_gpu);

    float milliseconds = 0;
    cudaEventElapsedTime(&milliseconds, start_gpu, stop_gpu);
    double gpu_time = milliseconds / 1000.0;
    
    cout << "GPU Time (Parallel): " << gpu_time << " seconds" << endl;
    
    // Copy result back to host
    cudaMemcpy(h_C_gpu, d_C, size_C, cudaMemcpyDeviceToHost);

    cout << "============================================" << endl;
    double speedup = serial_time / gpu_time;
    cout << "Speedup (Serial / CUDA): " << speedup << "x" << endl;
    cout << "============================================" << endl;

    // Verify correctness (optional, just check a few elements)
    bool correct = true;
    for(int i=0; i<10; i++) {
        // Floating point comparison with a small epsilon
        if (abs(h_C_cpu[i] - h_C_gpu[i]) > 1e-6) {
            correct = false;
            break;
        }
    }
    if (correct) cout << "Verification: SUCCESS! (GPU results match CPU)" << endl;
    else cout << "Verification: FAILED!" << endl;

    // Free memory
    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);
    delete[] h_A;
    delete[] h_B;
    delete[] h_C_cpu;
    delete[] h_C_gpu;

    return 0;
}
