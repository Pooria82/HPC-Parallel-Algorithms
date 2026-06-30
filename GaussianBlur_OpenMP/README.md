# Gaussian Blur Image Filter - OpenMP Version

This part of the project focuses on implementing a Gaussian Blur filter on an image using parallel processing on multi-core Central Processing Units (CPUs). This code leverages the `CImg` library for image processing and **OpenMP** to distribute the workload across multiple CPU cores (threads).

## How to Run the Program
To make running this project as easy as possible, an automated batch script (`run.bat`) is provided. You need a Windows environment with a C++ compiler (like `MSVC`).

### Using the Automated Script
Simply double-click the `run.bat` file in this folder, or run it from the command line:
```powershell
.\run.bat
```
This script will automatically:
1. Load the Visual Studio Developer Command Prompt variables.
2. Compile the source code with the necessary flags (`/O2`, `/openmp`, and linking `user32.lib` etc.).
3. Execute the compiled `main.exe` program immediately.

## What Happens After Execution?
1. The program loads the original `input.jpg` file from the input directory.
2. Using processor threads from **1 to 20 threads**, it sequentially applies the blur algorithm to the image.
3. At each step, the execution time is logged to the console, allowing you to clearly observe the `Speedup` as the number of threads increases.
4. Finally, the resulting blurred image is saved with the `.bmp` format in the output folder (`img/output/bmp`).
