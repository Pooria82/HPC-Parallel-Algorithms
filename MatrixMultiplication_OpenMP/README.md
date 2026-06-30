# Matrix Multiplication - OpenMP Version

In this section of the project, the computationally intensive operation of multiplying two large matrices is implemented on multi-core processors (CPUs). It uses **OpenMP** technology to distribute the mathematical operations across multiple CPU cores, which leads to a significant increase in execution speed on powerful processors.

## How to Run the Program
To run this project, you need a Windows environment with a C++ compiler capable of supporting OpenMP directives.

### 1. Compiling the Source Code
Open a developer command-line terminal (like `Developer Command Prompt` in Visual Studio) and enter the following command to build the program:
```powershell
cl.exe main.cpp /EHsc /O2 /openmp
```
- `/openmp` flag: Instructs the compiler to process `#pragma omp` control lines and enable multithreaded execution.

### 2. Executing the Program
After compilation, the `main.exe` program is generated. Run it using the following command:
```powershell
.\main.exe
```

## What Happens After Execution?
1. The program automatically generates two extremely large random matrices (with dimensions 1500x2000 and 2000x1800) containing floating-point values.
2. The matrix multiplication is first performed in a completely serial, single-core mode (`Serial Time`), and its time is recorded.
3. In subsequent steps, the multiplication process is repeated using from 1 up to 20 processing threads.
4. After completing each step, the program prints the execution time and the **Speedup** (performance improvement ratio compared to the serial mode) to the terminal.
