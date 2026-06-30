#include "BarnesHut.h"
#include <iostream>

using namespace std;

// Professional __restrict__ pointers for better cache utilization and memory alias guarantees
__device__ void compute_force_device(int body_idx, const Node* __restrict__ d_tree, Body* __restrict__ d_bodies, float theta) {
    int stack[64];
    int top = 0;
    stack[top++] = 0;
    
    float fx = 0.0f, fy = 0.0f, fz = 0.0f;
    float4 b_pos = d_bodies[body_idx].pos_mass;
    
    while(top > 0) {
        int node = stack[--top];
        
        // Coalesced float4 read
        float4 cm = d_tree[node].cm_mass; 
        int num_b = d_tree[node].num_bodies;
        
        if (num_b == 0) continue;
        
        if (num_b == 1) {
            if (d_tree[node].body_id != body_idx) {
                float dx = cm.x - b_pos.x;
                float dy = cm.y - b_pos.y;
                float dz = cm.z - b_pos.z;
                float dist_sq = dx*dx + dy*dy + dz*dz + 1e-9f;
                float inv_dist = rsqrtf(dist_sq);
                float f_inv_dist = (G * cm.w) * inv_dist * inv_dist * inv_dist;
                fx += f_inv_dist * dx;
                fy += f_inv_dist * dy;
                fz += f_inv_dist * dz;
            }
        } else {
            float dx = cm.x - b_pos.x;
            float dy = cm.y - b_pos.y;
            float dz = cm.z - b_pos.z;
            float dist_sq = dx*dx + dy*dy + dz*dz + 1e-9f;
            float inv_dist = rsqrtf(dist_sq);
            
            float4 bounds = d_tree[node].bounds;
            if (bounds.w * inv_dist < theta) {
                float f_inv_dist = (G * cm.w) * inv_dist * inv_dist * inv_dist;
                fx += f_inv_dist * dx;
                fy += f_inv_dist * dy;
                fz += f_inv_dist * dz;
            } else {
                #pragma unroll
                for(int i = 0; i < 8; i++) {
                    int child = d_tree[node].child[i];
                    if (child != -1) {
                        stack[top++] = child;
                    }
                }
            }
        }
    }
    
    d_bodies[body_idx].force = make_float3(fx, fy, fz);
}

__global__ void force_kernel(const Node* __restrict__ d_tree, Body* __restrict__ d_bodies, int N, float theta) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < N) {
        compute_force_device(idx, d_tree, d_bodies, theta);
    }
}

// Orchestrator for GPU Force execution
void run_force_gpu(Node* h_tree, Body* h_bodies, int N, float theta, double& gpu_time, int& blocks, int& threads) {
    // We assume the maximum number of nodes could be around 10 * N for safety
    int MAX_NODES = N * 10;
    
    size_t size_bodies = N * sizeof(Body);
    size_t size_tree = MAX_NODES * sizeof(Node);
    
    Body* d_bodies;
    Node* d_tree;
    cudaMalloc((void**)&d_bodies, size_bodies);
    cudaMalloc((void**)&d_tree, size_tree);
    
    // Copy the tree built by OpenMP CPU to the GPU
    cudaMemcpy(d_bodies, h_bodies, size_bodies, cudaMemcpyHostToDevice);
    cudaMemcpy(d_tree, h_tree, size_tree, cudaMemcpyHostToDevice);
    
    // Block size of 256 threads (multiple of warp size 32)
    threads = 256;
    blocks = (N + threads - 1) / threads;
    
    cudaEvent_t start_gpu, stop_gpu;
    cudaEventCreate(&start_gpu);
    cudaEventCreate(&stop_gpu);

    cudaEventRecord(start_gpu);
    
    force_kernel<<<blocks, threads>>>(d_tree, d_bodies, N, theta);
    
    // Check for kernel launch errors
    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess) {
        std::cerr << "CUDA Error: " << cudaGetErrorString(err) << std::endl;
    }
    
    cudaDeviceSynchronize();
    
    cudaEventRecord(stop_gpu);
    cudaEventSynchronize(stop_gpu);

    float gpu_ms = 0;
    cudaEventElapsedTime(&gpu_ms, start_gpu, stop_gpu);
    gpu_time = gpu_ms / 1000.0;
    
    // Copy back the bodies with the computed forces
    cudaMemcpy(h_bodies, d_bodies, size_bodies, cudaMemcpyDeviceToHost);

    cudaFree(d_bodies);
    cudaFree(d_tree);
}
