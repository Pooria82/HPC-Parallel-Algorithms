@echo off
echo ========================================
echo Compiling GaussianBlur_CUDA...
echo ========================================
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v13.3\bin\nvcc.exe" -o main.exe main.cu -O3 user32.lib gdi32.lib shell32.lib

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
echo Running GaussianBlur_CUDA...
echo ========================================
.\main.exe "img\input\jpg\input.jpg" "img\output\output.jpg"

echo.
echo ========================================
echo Finished!
echo ========================================
pause
