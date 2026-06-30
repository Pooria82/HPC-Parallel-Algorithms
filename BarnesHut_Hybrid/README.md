# Barnes-Hut Cosmic Simulation - Hybrid Version (OpenMP + CUDA)

This section is the most advanced part of the parallelization projects. The `Barnes-Hut` algorithm is designed for simulating the gravitational forces of cosmic bodies ($N$-Body) with an algorithmic complexity of $O(N \log N)$. Since this algorithm combines irregular tree structures (suitable for the CPU) and repetitive gravity calculations (suitable for the GPU), it features a **Hybrid** implementation combining OpenMP and CUDA technologies.

## How to Run the Program
To make running this project as easy as possible, an automated batch script (`run.bat`) is provided. You need the `CUDA Toolkit` installed and a compatible Windows environment.

### Using the Automated Script
Simply double-click the `run.bat` file in this folder, or run it from the command line:
```powershell
.\run.bat
```
This script will automatically:
1. Load the required Visual Studio Developer and CUDA environment variables.
2. Compile both the CPU and GPU source files using `nvcc` with the necessary flags (`-O3`, `-Xcompiler "/openmp"`, and `-use_fast_math`).
3. Execute the compiled `BarnesHut.exe` simulation program immediately.

## What Happens After Execution?
1. The program generates the 3D coordinates and masses of **200,000 spatial particles** randomly.
2. As a baseline, the simulation first measures tree building and force distribution using OpenMP threads (from 1 to 20 CPU threads) and displays the reduction in time.
3. Next comes the **Hybrid** execution:
   - **Phase 1 (on CPU):** The algorithm uses all available threads to build the hierarchical quad-tree data structure (Octree) for all particles in a fraction of a second.
   - **Phase 2 (on GPU):** The processed tree is copied into the graphics card. The `CUDA` cores traverse this tree to compute all forces applied to each body by the other bodies with an $N \log N$ approximation in a matter of milliseconds.
4. Finally, the tree building time on the CPU, the force distribution time on the GPU, the total hybrid time, and the **Speedup** (the improvement of the hybrid execution over the serial execution) are displayed on the screen.
