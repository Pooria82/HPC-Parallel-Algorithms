#include "BarnesHut.h"
#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>

using namespace std;
using namespace std::chrono;

int main() {
    int N = 200000;
    cout << "============================================" << endl;
    cout << "Professional Hybrid Barnes-Hut Simulation (OpenMP + CUDA)" << endl;
    cout << "Bodies: " << N << endl;
    cout << "Theta: " << THETA << endl;
    cout << "============================================" << endl;

    // Allocate host memory
    Body* h_bodies = new Body[N];
    int MAX_NODES = N * 10;
    Node* h_tree = new Node[MAX_NODES];
    
    // Initialize
    init_system(h_bodies, N);
    
    // CPU OpenMP Benchmark
    cout << "Running CPU Benchmark (OpenMP) from 1 to 20 threads..." << endl;
    int max_num_threads = 20;
    double serial_time = 0.0;
    
    for (int i = 1; i <= max_num_threads; i++) {
        double start_t = omp_get_wtime();
        
        omp_set_num_threads(i);
        int node_count = 0;
        
        // 1. Build tree sequentially + CoM parallel inside
        build_tree_cpu(h_tree, h_bodies, N, node_count);
        
        // 2. Compute forces parallel on CPU to benchmark OpenMP scaling
        #pragma omp parallel for schedule(dynamic)
        for (int b = 0; b < N; b++) {
            compute_force_cpu(b, h_tree, h_bodies, THETA);
        }
        
        double end_t = omp_get_wtime();
        double time_taken = end_t - start_t;
        
        if (i == 1) serial_time = time_taken;
        
        cout << "Thread num: " << i << "\tTime: " << time_taken << " s\tSpeedup: " << serial_time/time_taken << "x" << endl;
    }

    // Run the Hybrid CUDA part
    cout << "============================================" << endl;
    cout << "Running GPU calculation (CUDA Hybrid)..." << endl;
    
    // 1. Build tree on CPU with maximum threads
    omp_set_num_threads(20);
    int node_count = 0;
    double start_build = omp_get_wtime();
    build_tree_cpu(h_tree, h_bodies, N, node_count);
    double build_time = omp_get_wtime() - start_build;
    
    // 2. Compute forces on GPU
    double gpu_force_time = 0.0;
    int blocks = 0, threads = 0;
    
    run_force_gpu(h_tree, h_bodies, N, THETA, gpu_force_time, blocks, threads);
    
    // Total hybrid time = CPU Tree build time + GPU force calculation time
    double total_hybrid_time = build_time + gpu_force_time;
    
    cout << "CUDA Configuration:" << endl;
    cout << "Block Size: " << threads << endl;
    cout << "Grid Size: " << blocks << endl;
    cout << "CPU Tree Build Time: " << build_time << " s" << endl;
    cout << "GPU Force Calc Time: " << gpu_force_time << " s" << endl;
    cout << "Total Hybrid Time:   " << total_hybrid_time << " s" << endl;
    cout << "============================================" << endl;
    
    double hybrid_speedup = serial_time / total_hybrid_time;
    cout << "Hybrid Speedup vs Serial CPU: " << hybrid_speedup << "x" << endl;
    cout << "============================================" << endl;

    delete[] h_bodies;
    delete[] h_tree;

    return 0;
}
