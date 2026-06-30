# Matrix Multiplication - CUDA Version

In this section, we have implemented the basic matrix multiplication algorithm using the architecture of NVIDIA graphics cards and the **CUDA** programming environment. By utilizing the structure of blocks and grids in CUDA, mathematical calculations of matrices—which are highly data-parallel—are distributed among thousands of threads on the graphics card.

## How to Run the Program
To compile and execute the program, you need to have the NVIDIA driver and the `CUDA Toolkit` installed on Windows.

### 1. Compiling the Source Code
In the `Developer Command Prompt` environment or directly via `nvcc`, navigate to the current folder and call the following command to build the project:
```powershell
nvcc main.cu -o MatMul.exe -O3
```

### 2. Executing the Program
Run the generated file without passing any additional arguments:
```powershell
.\MatMul.exe
```

## What Happens After Execution?
1. The program generates three large matrices in RAM with dimensions $1500 \times 2000$ (first matrix) and $2000 \times 1800$ (second matrix), plus a third matrix for the results. They are populated with random values.
2. As a baseline benchmark, the program initially performs the multiplication on a single CPU core and measures its execution time.
3. Next, the program allocates space in the graphics card memory (`Device Memory`), transfers the matrices, and launches the kernel functions across a grid-based dimension.
4. The processing time taken by the graphics card (`GPU Time`) is reported.
5. The system calculates the **Speedup** provided by the GPU compared to the CPU.
6. Finally, a Verification step is executed, which compares the GPU output matrix with the CPU output matrix. If there are no discrepancies, a `SUCCESS!` message is displayed to the user.
