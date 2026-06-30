# Gaussian Blur Image Filter - CUDA Version

This part of the project presents the implementation of the Gaussian Blur algorithm on the Graphics Processing Unit (GPU) using **NVIDIA CUDA** technology. Thanks to the thousands of processing cores available on the graphics card, the processing speed of this program is significantly higher than that of CPU-based versions.

## How to Run the Program
To make running this project as easy as possible, an automated batch script (`run.bat`) is provided. You need a Windows operating system, an NVIDIA graphics card, and the `CUDA Toolkit` installed.

### Using the Automated Script
Simply double-click the `run.bat` file in this folder, or run it from the command line:
```powershell
.\run.bat
```
This script will automatically:
1. Load the required Visual Studio Developer and CUDA environment variables.
2. Compile the source code using the `nvcc` compiler with the necessary flags (`-O3` and linking `user32.lib` etc.).
3. Execute the compiled `main.exe` program and pass the required image paths automatically.

## What Happens After Execution?
1. The program reads the specified image.
2. The image matrix and filter (a 25x25 kernel) are copied onto the `Device` memory (VRAM).
3. First, the image is blurred on the main CPU (`Serial Execution`), and the elapsed time is recorded.
4. Immediately afterward, the same image is blurred utilizing the `CUDA` cores of the graphics processor (`CUDA Execution`).
5. Finally, the system compares the execution time on the CPU and the GPU, displaying the **Speedup** (GPU acceleration ratio).
6. The blurred image is saved in the specified output path (`img/output`).
