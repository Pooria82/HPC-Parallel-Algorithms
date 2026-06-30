@echo off
echo ========================================
echo Compiling MatrixMultiplication_OpenMP...
echo ========================================
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

cl.exe main.cpp /EHsc /O2 /openmp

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
echo Running MatrixMultiplication_OpenMP...
echo ========================================
.\main.exe

echo.
echo ========================================
echo Finished!
echo ========================================
pause
