#ifndef BARNES_HUT_H
#define BARNES_HUT_H

#include <cuda_runtime.h>
#include <device_launch_parameters.h>

// Professional Clean Code approach: Use vectorized float4 for coalesced memory access
struct Body {
    float4 pos_mass; // x, y, z, mass
    float3 vel;      // vx, vy, vz
    float3 force;    // fx, fy, fz
};

struct Node {
    float4 cm_mass; // center of mass (x, y, z) and total mass (w)
    float4 bounds;  // center of bounding box (x, y, z) and size/width (w)
    int child[8];   // array indices of children nodes
    int body_id;    // -1 if internal node, index of body if leaf
    int num_bodies; // number of bodies contained in this subtree
};

// Simulation Constants
#define THETA 0.5f
#define G 1.0f

// Declarations
void init_system(Body* bodies, int n);
void build_tree_cpu(Node* tree, Body* bodies, int n, int& node_count);
void compute_force_cpu(int body_idx, Node* c_tree, Body* c_bodies, float theta);
void run_force_gpu(Node* d_tree, Body* d_bodies, int n, float theta, double& gpu_time, int& blocks, int& threads);

#endif
