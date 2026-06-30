# Matrix Multiplication - CUDA Version

In this section, we have implemented the basic matrix multiplication algorithm using the architecture of NVIDIA graphics cards and the **CUDA** programming environment. By utilizing the structure of blocks and grids in CUDA, mathematical calculations of matrices—which are highly data-parallel—are distributed among thousands of threads on the graphics card.

## How to Run the Program
To make running this project as easy as possible, an automated batch script (`run.bat`) is provided. You need to have the NVIDIA driver and the `CUDA Toolkit` installed on Windows.

### Using the Automated Script
Simply double-click the `run.bat` file in this folder, or run it from the command line:
```powershell
.\run.bat
```
This script will automatically:
1. Load the required Visual Studio Developer and CUDA environment variables.
2. Compile the source code using the `nvcc` compiler with the necessary flags (`-O3`).
3. Execute the compiled `MatMul.exe` program immediately.

## What Happens After Execution?
1. The program generates three large matrices in RAM with dimensions $1500 \times 2000$ (first matrix) and $2000 \times 1800$ (second matrix), plus a third matrix for the results. They are populated with random values.
2. As a baseline benchmark, the program initially performs the multiplication on a single CPU core and measures its execution time.
3. Next, the program allocates space in the graphics card memory (`Device Memory`), transfers the matrices, and launches the kernel functions across a grid-based dimension.
4. The processing time taken by the graphics card (`GPU Time`) is reported.
5. The system calculates the **Speedup** provided by the GPU compared to the CPU.
6. Finally, a Verification step is executed, which compares the GPU output matrix with the CPU output matrix. If there are no discrepancies, a `SUCCESS!` message is displayed to the user.
