# High-Performance Multicore & GPU Programming Projects

Welcome to the **High-Performance Computing** project repository! This repository contains a collection of computationally intensive algorithms that have been aggressively optimized and parallelized using **OpenMP** (for multi-core CPUs) and **NVIDIA CUDA** (for GPUs).

This project was developed to demonstrate the immense difference between traditional serial programming and modern parallel programming across various real-world scenarios.

## Table of Contents
This repository is divided into 5 distinct sub-projects. Each folder contains its own source code, images, and a dedicated `README.md` with detailed execution logs.

1. **[Matrix Multiplication (OpenMP)](./MatrixMultiplication_OpenMP)**: Accelerates standard matrix multiplication for very large matrices across all available CPU threads.
2. **[Matrix Multiplication (CUDA)](./MatrixMultiplication_CUDA)**: Distributes matrix operations across thousands of CUDA cores for massive speedups.
3. **[Gaussian Blur Image Filter (OpenMP)](./GaussianBlur_OpenMP)**: Applies a heavyweight 2D convolution matrix (Gaussian Blur filter) on high-resolution images using multithreaded CPU processing.
4. **[Gaussian Blur Image Filter (CUDA)](./GaussianBlur_CUDA)**: Harnesses the parallel grid and block architecture of the GPU to apply the convolution filter on each pixel simultaneously.
5. **[Barnes-Hut N-Body Simulation (Hybrid)](./BarnesHut_Hybrid)**: A highly advanced implementation of the $O(N \log N)$ Barnes-Hut algorithm for cosmic gravity simulation. This section uses a **Hybrid** approach where the CPU (via OpenMP) handles irregular tree building (Octree) and the GPU (via CUDA) processes the massive gravitational forces.

## Prerequisites
To compile and run these projects, you need:
- **Windows OS**
- **C++ Compiler:** Microsoft Visual Studio (MSVC / `cl.exe`) installed with the Desktop development with C++ workload.
- **NVIDIA GPU & CUDA Toolkit:** Required for compiling and running the `.cu` sections (Tested with CUDA Toolkit v13.x).

## How to Run the Projects
To make testing as straightforward as possible, **automated batch scripts** have been provided.

### 1. Running Individual Sections
Inside each of the 5 project folders, you will find a `run.bat` file. 
Simply double-click the `run.bat` file (or run it via CMD/PowerShell). The script will:
- Automatically load the required Visual Studio and CUDA environment variables.
- Compile the code with the absolute best optimization flags (`/O2`, `-O3`, `/openmp`, etc.).
- Execute the resulting `.exe` and display the **Performance Benchmarks** and **Speedup Metrics** directly in the console.

### 2. Cleaning Up Workspace
In the root directory, there is a `clean_all.bat` script. Run this script to instantly delete all generated executables (`.exe`), intermediate build files (`.obj`, `.lib`), and generated blurred images, bringing the repository back to a clean state.

## Highlights
- **Performance:** In the Matrix Multiplication project, the CUDA implementation achieves over **40x speedup** compared to the serial CPU code.
- **Hybrid Architecture:** The Barnes-Hut simulation dynamically balances workloads, maximizing hardware utilization by matching tasks to their most suited processing unit (Tree structures on CPU, raw math on GPU).

---
*Feel free to explore each folder's `README.md` for deeper algorithmic explanations and compilation details.*
