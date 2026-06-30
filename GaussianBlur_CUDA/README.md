# Gaussian Blur Image Filter - CUDA Version

This part of the project presents the implementation of the Gaussian Blur algorithm on the Graphics Processing Unit (GPU) using **NVIDIA CUDA** technology. Thanks to the thousands of processing cores available on the graphics card, the processing speed of this program is significantly higher than that of CPU-based versions.

## How to Run the Program
To run this project, you need a Windows operating system, an NVIDIA graphics card, the installed `CUDA Toolkit`, and the `nvcc` compiler.

### 1. Compiling the Source Code
Open the Developer Command Prompt or Windows CMD (equipped with CUDA environment variables), navigate to this folder, and enter the following command:
```powershell
nvcc -o main.exe main.cu -O3 user32.lib gdi32.lib shell32.lib
```
- `-O3` flag: For maximum optimization of the compiled code.
- Windows libraries (`user32.lib`, etc.): To support the `CImg` library for managing windows and image files.

### 2. Executing the Program
After compilation, the program is ready to receive the input image path and output save path:
```powershell
.\main.exe "img/input/jpg/input.jpg" "img/output/output.jpg"
```
*Note: Failing to pass arguments to the program may cause errors, so make sure to provide the paths as shown in the command above.*

## What Happens After Execution?
1. The program reads the specified image.
2. The image matrix and filter (a 25x25 kernel) are copied onto the `Device` memory (VRAM).
3. First, the image is blurred on the main CPU (`Serial Execution`), and the elapsed time is recorded.
4. Immediately afterward, the same image is blurred utilizing the `CUDA` cores of the graphics processor (`CUDA Execution`).
5. Finally, the system compares the execution time on the CPU and the GPU, displaying the **Speedup** (GPU acceleration ratio).
6. The blurred image is saved in the specified output path (`img/output`).
