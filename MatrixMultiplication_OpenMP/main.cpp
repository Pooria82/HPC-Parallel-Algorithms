#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>
#include <random>

using namespace std;

// Function to multiply matrices A and B into C sequentially (for verification/baseline)
void multiplySequential(const double* A, const double* B, double* C, int n, int m, int k) {
    // Reset C
    for (int i = 0; i < n * k; i++) C[i] = 0.0;
    
    // Optimized loop order (i-l-j) for cache locality
    for (int i = 0; i < n; i++) {
        for (int l = 0; l < m; l++) {
            double a_il = A[i * m + l];
            for (int j = 0; j < k; j++) {
                C[i * k + j] += a_il * B[l * k + j];
            }
        }
    }
}

// Function to multiply matrices A and B into C in parallel
void multiplyParallel(const double* A, const double* B, double* C, int n, int m, int k, int num_threads) {
    // Reset C
    for (int i = 0; i < n * k; i++) C[i] = 0.0;
    
    // OpenMP parallel region
    #pragma omp parallel for num_threads(num_threads) schedule(dynamic)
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
    cout << "Matrix Multiplication Benchmarks (OpenMP)" << endl;
    cout << "Matrix A: " << n << " x " << m << endl;
    cout << "Matrix B: " << m << " x " << k << endl;
    cout << "Matrix C: " << n << " x " << k << endl;
    cout << "============================================" << endl;

    // Allocate 1D arrays for matrices (Flat allocation for performance)
    double* A = new double[n * m];
    double* B = new double[m * k];
    double* C = new double[n * k];

    // Initialize matrices with random double values
    mt19937_64 rng(42); // Fixed seed for reproducibility
    uniform_real_distribution<double> dist(0.0, 1.0);

    for (int i = 0; i < n * m; i++) A[i] = dist(rng);
    for (int i = 0; i < m * k; i++) B[i] = dist(rng);

    // Get max threads
    int max_num_threads = omp_get_max_threads();
    cout << "Max threads available: " << max_num_threads << endl;
    cout << "============================================" << endl;

    // Run tests
    double serial_time = 0.0;

    // We follow the project's exact required for-loop structure
    for (int i = 1; i <= max_num_threads; i++)
    {
        double start_t = omp_get_wtime();
        
        multiplyParallel(A, B, C, n, m, k, i);
        
        double end_t = omp_get_wtime();
        double elapsed = end_t - start_t;

        if (i == 1) {
            serial_time = elapsed; // Time with 1 thread is our baseline
        }
        
        double speedup = serial_time / elapsed;
        
        // Print exactly in the format requested, plus speedup
        cout << "thread num: " << i << " \ttime: " << elapsed << " s \tSpeedup: " << speedup << "x" << endl;
    }

    // Free memory
    delete[] A;
    delete[] B;
    delete[] C;

    return 0;
}
