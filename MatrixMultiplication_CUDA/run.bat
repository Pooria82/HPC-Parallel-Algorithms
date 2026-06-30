@echo off
echo ========================================
echo Compiling MatrixMultiplication_CUDA...
echo ========================================
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v13.3\bin\nvcc.exe" main.cu -o MatMul.exe -O3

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
echo Running MatrixMultiplication_CUDA...
echo ========================================
.\MatMul.exe

echo.
echo ========================================
echo Finished!
echo ========================================
pause
