# Barnes-Hut Cosmic Simulation - Hybrid Version (OpenMP + CUDA)

This section is the most advanced part of the parallelization projects. The `Barnes-Hut` algorithm is designed for simulating the gravitational forces of cosmic bodies ($N$-Body) with an algorithmic complexity of $O(N \log N)$. Since this algorithm combines irregular tree structures (suitable for the CPU) and repetitive gravity calculations (suitable for the GPU), it features a **Hybrid** implementation combining OpenMP and CUDA technologies.

## How to Run the Program
You need the `CUDA Toolkit` installed and a compatible Windows environment (Visual Studio developer environment).

### 1. Compiling the Source Code
The files for this section are split (`.cpp` for the processor and `.cu` for the graphics card). Using the Visual Studio Command Line environment, copy and execute the following command exactly:
```powershell
nvcc main.cpp CPU_Tree.cpp GPU_Force.cu -o BarnesHut.exe -O3 -Xcompiler "/openmp" -use_fast_math
```
- `-Xcompiler "/openmp"` flag: Ensures that `nvcc` correctly passes the OpenMP directives found in the processor files to the underlying C++ compiler (`cl.exe`).
- `-use_fast_math` flag: Applies faster mathematical calculations on the graphics card (e.g., faster inverse square roots in gravity formulas).

### 2. Executing the Program
After compilation, the program is ready to run:
```powershell
.\BarnesHut.exe
```

## What Happens After Execution?
1. The program generates the 3D coordinates and masses of **200,000 spatial particles** randomly.
2. As a baseline, the simulation first measures tree building and force distribution using OpenMP threads (from 1 to 20 CPU threads) and displays the reduction in time.
3. Next comes the **Hybrid** execution:
   - **Phase 1 (on CPU):** The algorithm uses all available threads to build the hierarchical quad-tree data structure (Octree) for all particles in a fraction of a second.
   - **Phase 2 (on GPU):** The processed tree is copied into the graphics card. The `CUDA` cores traverse this tree to compute all forces applied to each body by the other bodies with an $N \log N$ approximation in a matter of milliseconds.
4. Finally, the tree building time on the CPU, the force distribution time on the GPU, the total hybrid time, and the **Speedup** (the improvement of the hybrid execution over the serial execution) are displayed on the screen.
