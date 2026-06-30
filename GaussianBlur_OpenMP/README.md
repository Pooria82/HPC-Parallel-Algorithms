# Gaussian Blur Image Filter - OpenMP Version

This part of the project focuses on implementing a Gaussian Blur filter on an image using parallel processing on multi-core Central Processing Units (CPUs). This code leverages the `CImg` library for image processing and **OpenMP** to distribute the workload across multiple CPU cores (threads).

## How to Run the Program
To run this project, you need a Windows environment with a C++ compiler (preferably `MSVC` or the `Visual Studio Developer Command Prompt`).

### 1. Compiling the Source Code
Open the Microsoft Developer Command Prompt, navigate to this folder, and enter the following command to compile the code:
```powershell
cl.exe main.cpp /EHsc /O2 /openmp user32.lib gdi32.lib shell32.lib
```
- `/O2` flag: For speed optimization.
- `/openmp` flag: To enable parallel processing functions and OpenMP directives.
- Windows libraries (`user32.lib`, etc.): To support the `CImg` image display library.

### 2. Executing the Program
After compilation, the `main.exe` executable file will be generated. Run it using the following command:
```powershell
.\main.exe
```

## What Happens After Execution?
1. The program loads the original `input.jpg` file from the input directory.
2. Using processor threads from **1 to 20 threads**, it sequentially applies the blur algorithm to the image.
3. At each step, the execution time is logged to the console, allowing you to clearly observe the `Speedup` as the number of threads increases.
4. Finally, the resulting blurred image is saved with the `.bmp` format in the output folder (`img/output/bmp`).
