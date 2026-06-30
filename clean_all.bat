@echo off
echo ========================================
echo Cleaning all project outputs and build artifacts...
echo ========================================

echo Deleting executables and build files...
del /q /s *.exe *.obj *.pdb *.ilk *.exp *.lib 2>nul

echo Deleting output images...
del /q /s GaussianBlur_OpenMP\img\output\bmp\*.bmp 2>nul
del /q /s GaussianBlur_CUDA\img\output\bmp\*.bmp 2>nul
del /q /s GaussianBlur_CUDA\img\output\*.jpg 2>nul

echo ========================================
echo Clean complete! All outputs have been removed.
echo ========================================
pause
