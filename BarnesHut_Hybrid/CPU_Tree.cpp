#include "BarnesHut.h"
#include <iostream>
#include <random>
#include <cmath>
#include <omp.h>

using namespace std;

// Allocate a new node in the flat array
int alloc_node(Node* tree, int& node_count, float x, float y, float z, float size) {
    int idx = node_count++;
    tree[idx].cm_mass = make_float4(0.0f, 0.0f, 0.0f, 0.0f);
    tree[idx].bounds = make_float4(x, y, z, size);
    for(int i = 0; i < 8; i++) {
        tree[idx].child[i] = -1;
    }
    tree[idx].body_id = -1;
    tree[idx].num_bodies = 0;
    return idx;
}

// Determine which of the 8 octants a body falls into
int get_octant(Node* tree, int node_idx, float bx, float by, float bz) {
    int oct = 0;
    if (bx >= tree[node_idx].bounds.x) oct |= 1;
    if (by >= tree[node_idx].bounds.y) oct |= 2;
    if (bz >= tree[node_idx].bounds.z) oct |= 4;
    return oct;
}

// Get the geometric center and size of a specific octant
void get_child_bounds(Node* tree, int node_idx, int oct, float& cx, float& cy, float& cz, float& csize) {
    csize = tree[node_idx].bounds.w / 2.0f;
    float offset = csize / 2.0f;
    cx = tree[node_idx].bounds.x + ((oct & 1) ? offset : -offset);
    cy = tree[node_idx].bounds.y + ((oct & 2) ? offset : -offset);
    cz = tree[node_idx].bounds.z + ((oct & 4) ? offset : -offset);
}

// Recursively insert a body into the tree
void insert_body(Node* tree, Body* bodies, int& node_count, int node_idx, int body_id) {
    if (tree[node_idx].num_bodies == 0) {
        tree[node_idx].body_id = body_id;
        tree[node_idx].num_bodies = 1;
        return;
    }
    
    if (tree[node_idx].num_bodies == 1) {
        // Node is a leaf with 1 body. Subdivide it!
        int existing_body = tree[node_idx].body_id;
        tree[node_idx].body_id = -1;
        
        int oct1 = get_octant(tree, node_idx, bodies[existing_body].pos_mass.x, bodies[existing_body].pos_mass.y, bodies[existing_body].pos_mass.z);
        if (tree[node_idx].child[oct1] == -1) {
            float cx, cy, cz, csize;
            get_child_bounds(tree, node_idx, oct1, cx, cy, cz, csize);
            tree[node_idx].child[oct1] = alloc_node(tree, node_count, cx, cy, cz, csize);
        }
        insert_body(tree, bodies, node_count, tree[node_idx].child[oct1], existing_body);
    }
    
    // Insert the new body
    int oct2 = get_octant(tree, node_idx, bodies[body_id].pos_mass.x, bodies[body_id].pos_mass.y, bodies[body_id].pos_mass.z);
    if (tree[node_idx].child[oct2] == -1) {
        float cx, cy, cz, csize;
        get_child_bounds(tree, node_idx, oct2, cx, cy, cz, csize);
        tree[node_idx].child[oct2] = alloc_node(tree, node_count, cx, cy, cz, csize);
    }
    insert_body(tree, bodies, node_count, tree[node_idx].child[oct2], body_id);
    
    tree[node_idx].num_bodies++;
}

// Compute center of mass recursively
void compute_mass(Node* tree, Body* bodies, int node_idx) {
    if (tree[node_idx].num_bodies == 0) return;
    
    if (tree[node_idx].num_bodies == 1) {
        int b = tree[node_idx].body_id;
        tree[node_idx].cm_mass = bodies[b].pos_mass;
        return;
    }
    
    float total_m = 0, cmx = 0, cmy = 0, cmz = 0;
    
    for(int i = 0; i < 8; i++) {
        int child = tree[node_idx].child[i];
        if (child != -1) {
            compute_mass(tree, bodies, child);
        }
    }
    
    for(int i = 0; i < 8; i++) {
        int child = tree[node_idx].child[i];
        if (child != -1) {
            float m = tree[child].cm_mass.w;
            total_m += m;
            cmx += tree[child].cm_mass.x * m;
            cmy += tree[child].cm_mass.y * m;
            cmz += tree[child].cm_mass.z * m;
        }
    }
    
    tree[node_idx].cm_mass = make_float4(cmx / total_m, cmy / total_m, cmz / total_m, total_m);
}

// Main tree builder function called from main.cpp
void build_tree_cpu(Node* tree, Body* bodies, int n, int& node_count) {
    node_count = 0;
    float root_size = 100.0f;
    alloc_node(tree, node_count, 50.0f, 50.0f, 50.0f, root_size);
    
    for(int i = 0; i < n; i++) {
        insert_body(tree, bodies, node_count, 0, i);
    }
    
    // The top-level children can be computed in parallel with OpenMP
    #pragma omp parallel for schedule(dynamic)
    for(int i = 0; i < 8; i++) {
        int child = tree[0].child[i];
        if (child != -1) {
            compute_mass(tree, bodies, child);
        }
    }
    
    // Finally, aggregate the root
    float total_m = 0, cmx = 0, cmy = 0, cmz = 0;
    for(int i = 0; i < 8; i++) {
        int child = tree[0].child[i];
        if (child != -1) {
            float m = tree[child].cm_mass.w;
            total_m += m;
            cmx += tree[child].cm_mass.x * m;
            cmy += tree[child].cm_mass.y * m;
            cmz += tree[child].cm_mass.z * m;
        }
    }
    tree[0].cm_mass = make_float4(cmx / total_m, cmy / total_m, cmz / total_m, total_m);
}

// Compute force on a single body (CPU version for benchmarking baseline)
void compute_force_cpu(int body_idx, Node* c_tree, Body* c_bodies, float theta) {
    int stack[64];
    int top = 0;
    stack[top++] = 0;
    
    float fx = 0, fy = 0, fz = 0;
    float4 b_pos = c_bodies[body_idx].pos_mass;
    
    while(top > 0) {
        int node = stack[--top];
        if (c_tree[node].num_bodies == 0) continue;
        
        if (c_tree[node].num_bodies == 1) {
            if (c_tree[node].body_id != body_idx) {
                float dx = c_tree[node].cm_mass.x - b_pos.x;
                float dy = c_tree[node].cm_mass.y - b_pos.y;
                float dz = c_tree[node].cm_mass.z - b_pos.z;
                float dist_sq = dx*dx + dy*dy + dz*dz + 1e-9f;
                float inv_dist = 1.0f / sqrtf(dist_sq);
                float f_inv_dist = (G * c_tree[node].cm_mass.w) * inv_dist * inv_dist * inv_dist;
                fx += f_inv_dist * dx;
                fy += f_inv_dist * dy;
                fz += f_inv_dist * dz;
            }
        } else {
            float dx = c_tree[node].cm_mass.x - b_pos.x;
            float dy = c_tree[node].cm_mass.y - b_pos.y;
            float dz = c_tree[node].cm_mass.z - b_pos.z;
            float dist_sq = dx*dx + dy*dy + dz*dz + 1e-9f;
            float inv_dist = 1.0f / sqrtf(dist_sq);
            
            if (c_tree[node].bounds.w * inv_dist < theta) {
                float f_inv_dist = (G * c_tree[node].cm_mass.w) * inv_dist * inv_dist * inv_dist;
                fx += f_inv_dist * dx;
                fy += f_inv_dist * dy;
                fz += f_inv_dist * dz;
            } else {
                for(int i = 0; i < 8; i++) {
                    if (c_tree[node].child[i] != -1) {
                        stack[top++] = c_tree[node].child[i];
                    }
                }
            }
        }
    }
    c_bodies[body_idx].force = make_float3(fx, fy, fz);
}

// Randomly initialize bodies
void init_system(Body* bodies, int n) {
    mt19937 rng(42);
    uniform_real_distribution<float> pos_dist(0.0f, 100.0f);
    uniform_real_distribution<float> mass_dist(1.0f, 10.0f);
    
    for(int i = 0; i < n; i++) {
        bodies[i].pos_mass = make_float4(pos_dist(rng), pos_dist(rng), pos_dist(rng), mass_dist(rng));
        bodies[i].vel = make_float3(0.0f, 0.0f, 0.0f);
        bodies[i].force = make_float3(0.0f, 0.0f, 0.0f);
    }
}
