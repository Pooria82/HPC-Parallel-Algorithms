# Matrix Multiplication - OpenMP Version

In this section of the project, the computationally intensive operation of multiplying two large matrices is implemented on multi-core processors (CPUs). It uses **OpenMP** technology to distribute the mathematical operations across multiple CPU cores, which leads to a significant increase in execution speed on powerful processors.

## How to Run the Program
To make running this project as easy as possible, an automated batch script (`run.bat`) is provided. You need a Windows environment with a C++ compiler (like `MSVC`).

### Using the Automated Script
Simply double-click the `run.bat` file in this folder, or run it from the command line:
```powershell
.\run.bat
```
This script will automatically:
1. Load the Visual Studio Developer Command Prompt variables.
2. Compile the source code with the necessary flags (`/O2` and `/openmp`).
3. Execute the compiled `main.exe` program immediately.

## What Happens After Execution?
1. The program automatically generates two extremely large random matrices (with dimensions 1500x2000 and 2000x1800) containing floating-point values.
2. The matrix multiplication is first performed in a completely serial, single-core mode (`Serial Time`), and its time is recorded.
3. In subsequent steps, the multiplication process is repeated using from 1 up to 20 processing threads.
4. After completing each step, the program prints the execution time and the **Speedup** (performance improvement ratio compared to the serial mode) to the terminal.
