@echo off
echo ========================================
echo Compiling BarnesHut_Hybrid...
echo ========================================
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v13.3\bin\nvcc.exe" main.cpp CPU_Tree.cpp GPU_Force.cu -o BarnesHut.exe -O3 -Xcompiler "/openmp" -use_fast_math

if %errorlevel% neq 0 (
    echo.
    echo ========================================
    echo Compilation failed!
    echo ========================================
    pause
    exit /b %errorlevel%
)

echo.
echo ========================================
echo Running BarnesHut_Hybrid...
echo ========================================
.\BarnesHut.exe

echo.
echo ========================================
echo Finished!
echo ========================================
pause
