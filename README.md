# 🚀 HPC Parallel Algorithms: CUDA & OpenMP
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![CUDA](https://img.shields.io/badge/CUDA-13.x-76B900?logo=nvidia)](https://developer.nvidia.com/cuda-toolkit)
[![OpenMP](https://img.shields.io/badge/OpenMP-Enabled-blue?logo=c%2B%2B)](https://www.openmp.org/)
[![C++](https://img.shields.io/badge/C++-14%2F17-00599C?logo=c%2B%2B)](https://isocpp.org/)

Welcome to the **High-Performance Computing (HPC)** project repository! This repository contains a comprehensive collection of computationally intensive algorithms that have been aggressively optimized and parallelized using **OpenMP** (for multi-core CPUs) and **NVIDIA CUDA** (for GPUs).

This project was developed to demonstrate the immense difference between traditional serial programming and modern parallel programming across various real-world scenarios.

## 📂 Table of Contents
This repository is divided into 5 distinct sub-projects. Each folder contains its own source code, images, and a dedicated `README.md` with detailed algorithmic explanations and execution logs.

1. 🧮 **[Matrix Multiplication (OpenMP)](./MatrixMultiplication_OpenMP)**: Accelerates standard matrix multiplication for very large matrices ($1500 \times 2000$) across all available CPU threads.
2. ⚡ **[Matrix Multiplication (CUDA)](./MatrixMultiplication_CUDA)**: Distributes matrix operations across thousands of CUDA cores for massive speedups (over **40x speedup** compared to serial CPU).
3. 🖼️ **[Gaussian Blur Image Filter (OpenMP)](./GaussianBlur_OpenMP)**: Applies a heavyweight 2D convolution matrix ($25 \times 25$ Gaussian Blur filter) on high-resolution images using multithreaded CPU processing.
4. 🌌 **[Gaussian Blur Image Filter (CUDA)](./GaussianBlur_CUDA)**: Harnesses the parallel grid and block architecture of the GPU to apply the convolution filter on each pixel simultaneously.
5. 🪐 **[Barnes-Hut N-Body Simulation (Hybrid)](./BarnesHut_Hybrid)**: A highly advanced implementation of the $O(N \log N)$ Barnes-Hut algorithm for cosmic gravity simulation. This section uses a **Hybrid** approach where the CPU (via OpenMP) handles irregular tree building (Octree) and the GPU (via CUDA) processes the massive gravitational forces, achieving up to **15x speedup**.

## 🛠️ Prerequisites
To compile and run these projects locally, you need:
- **OS:** Windows 10/11
- **C++ Compiler:** Microsoft Visual Studio (MSVC / `cl.exe`) installed with the *Desktop development with C++* workload.
- **NVIDIA GPU & CUDA Toolkit:** Required for compiling and running the `.cu` sections (Tested with CUDA Toolkit v13.x).

## 🚀 How to Run the Projects
To make testing as straightforward as possible, **automated batch scripts** have been provided.

### 1. Running Individual Sections
Inside each of the 5 project folders, you will find a `run.bat` file. 
Simply double-click the `run.bat` file (or run it via CMD/PowerShell). The script will:
- Automatically load the required Visual Studio and CUDA environment variables.
- Compile the code with the absolute best optimization flags (`/O2`, `-O3`, `/openmp`, `-use_fast_math`, etc.).
- Execute the resulting `.exe` and display the **Performance Benchmarks** and **Speedup Metrics** directly in the console.

### 2. Cleaning Up Workspace
In the root directory, there is a `clean_all.bat` script. Run this script to instantly delete all generated executables (`.exe`), intermediate build files (`.obj`, `.lib`), and generated output images, bringing the repository back to a clean state.

## 📊 Documentation & Reports
A comprehensive LaTeX report containing plots, hardware specifications, and deep-dive analyses of the execution times (Speedup graphs) can be found in the **[Report](./Report)** directory.

## 📜 License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
