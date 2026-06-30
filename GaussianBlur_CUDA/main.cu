#include <iostream>
#define _USE_MATH_DEFINES
#include <cmath>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <chrono>
#define cimg_display 0
#include "cimg/CImg.h" // Assuming CImg.h is available in the include path or local dir

using namespace cimg_library;
using namespace std;

// Generate Gaussian filter
double *getGaussian1D(int height, int width, double sigma)
{
    double *filter = new double[height * width];
    double sum = 0.0;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            filter[i * width + j] = exp(-(i * i + j * j) / (2 * sigma * sigma)) / (2 * M_PI * sigma * sigma);
            sum += filter[i * width + j];
        }
    }

    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            filter[i * width + j] /= sum;

    return filter;
}

// Serial filter implementation
double *applyFilterSerial(double *image, double *filter, int width, int height, int filterWidth, int filterHeight)
{
    int newImageHeight = height - filterHeight + 1;
    int newImageWidth = width - filterWidth + 1;

    double *newImage = new double[3 * newImageWidth * newImageHeight];
    for (int i = 0; i < 3 * newImageWidth * newImageHeight; i++)
        newImage[i] = 0.0;

    for (int d = 0; d < 3; d++)
        for (int i = 0; i < newImageWidth; i++)
            for (int j = 0; j < newImageHeight; j++)
            {
                double sum = 0.0;
                for (int h = i; h < i + filterWidth; h++)
                    for (int w = j; w < j + filterHeight; w++)
                        sum += filter[(h - i) * filterHeight + (w - j)] * image[d * (width * height) + h * height + w];
                
                newImage[d * (newImageWidth * newImageHeight) + i * newImageHeight + j] = sum;
            }

    return newImage;
}

// CUDA Kernel
__global__ void applyFilterKernel(double *image, double *filter, double *newImage,
                                  int width, int height, int filterWidth, int filterHeight,
                                  int newImageWidth, int newImageHeight)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x; // x dimension of new image
    int j = blockIdx.y * blockDim.y + threadIdx.y; // y dimension of new image
    int d = blockIdx.z * blockDim.z + threadIdx.z; // color channel

    if (i < newImageWidth && j < newImageHeight && d < 3)
    {
        double sum = 0.0;
        for (int h = 0; h < filterWidth; h++)
        {
            for (int w = 0; w < filterHeight; w++)
            {
                sum += filter[h * filterHeight + w] * image[d * (width * height) + (i + h) * height + (j + w)];
            }
        }
        newImage[d * (newImageWidth * newImageHeight) + i * newImageHeight + j] = sum;
    }
}

int main(int argc, char const *argv[])
{
    string inputFile = "img/input/jpg/input.jpg";
    string outputFile = "img/output/bmp/input.bmp";
    if (argc >= 3) {
        inputFile = argv[1];
        outputFile = argv[2];
    }
    
    // Read input image
    CImg<unsigned char> originalImage(inputFile.c_str());

    int width = originalImage.width();
    int height = originalImage.height();

    cout << "Image size: " << width << " x " << height << endl;

    int filterHeight = 25;
    int filterWidth = 25;
    int newImageHeight = height - filterHeight + 1;
    int newImageWidth = width - filterWidth + 1;

    // Flatten original image array
    double *h_image = new double[3 * width * height];
    for (int k = 0; k < 3; k++)
        for (int x = 0; x < width; x++)
            for (int y = 0; y < height; y++)
                h_image[k * (width * height) + x * height + y] = originalImage(x, y, 0, k);

    // Pre-compute the Gaussian filter
    double *h_filter = getGaussian1D(filterHeight, filterWidth, 10.0);

    cout << "Filter size: " << filterWidth << " x " << filterHeight << endl;
    cout << "Sigma: 10.0" << endl;
    cout << "============================================" << endl;

    // ----- SERIAL EXECUTION -----
    cout << "Running Serial implementation..." << endl;
    auto start_serial = chrono::high_resolution_clock::now();
    double *h_result_serial = applyFilterSerial(h_image, h_filter, width, height, filterWidth, filterHeight);
    auto end_serial = chrono::high_resolution_clock::now();
    chrono::duration<double> serial_elapsed = end_serial - start_serial;
    cout << "Serial Execution Time: " << serial_elapsed.count() << " seconds" << endl;
    cout << "============================================" << endl;

    // ----- CUDA EXECUTION -----
    cout << "Running CUDA implementation..." << endl;
    
    double *d_image, *d_filter, *d_newImage;
    size_t imageSize = 3 * width * height * sizeof(double);
    size_t filterSize = filterWidth * filterHeight * sizeof(double);
    size_t newImageSize = 3 * newImageWidth * newImageHeight * sizeof(double);

    // Allocate Device Memory
    cudaError_t errMalloc1 = cudaMalloc(&d_image, imageSize);
    cudaError_t errMalloc2 = cudaMalloc(&d_filter, filterSize);
    cudaError_t errMalloc3 = cudaMalloc(&d_newImage, newImageSize);

    if (errMalloc1 != cudaSuccess || errMalloc2 != cudaSuccess || errMalloc3 != cudaSuccess) {
        cout << "CUDA Error during cudaMalloc: " << cudaGetErrorString(cudaGetLastError()) << endl;
        cout << "Please update your NVIDIA Display Driver to support this CUDA version." << endl;
        return 1;
    }

    // Copy data from Host to Device
    cudaMemcpy(d_image, h_image, imageSize, cudaMemcpyHostToDevice);
    cudaMemcpy(d_filter, h_filter, filterSize, cudaMemcpyHostToDevice);

    // Define Grid and Block Dimensions
    dim3 blockDim(16, 16, 1);
    dim3 gridDim((newImageWidth + blockDim.x - 1) / blockDim.x, 
                 (newImageHeight + blockDim.y - 1) / blockDim.y, 
                 3); // 3 channels

    auto start_cuda = chrono::high_resolution_clock::now();
    
    // Launch Kernel
    applyFilterKernel<<<gridDim, blockDim>>>(d_image, d_filter, d_newImage, width, height, filterWidth, filterHeight, newImageWidth, newImageHeight);
    
    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess) {
        cout << "CUDA Error during kernel launch: " << cudaGetErrorString(err) << endl;
    }
    
    // Wait for GPU to finish before stopping timer
    cudaDeviceSynchronize();
    auto end_cuda = chrono::high_resolution_clock::now();
    chrono::duration<double> cuda_elapsed = end_cuda - start_cuda;
    
    cout << "CUDA Execution Time: " << cuda_elapsed.count() << " seconds" << endl;
    cout << "Speedup (Serial / CUDA): " << serial_elapsed.count() / cuda_elapsed.count() << "x" << endl;
    cout << "============================================" << endl;

    // Copy result back to Host
    double *h_result_cuda = new double[3 * newImageWidth * newImageHeight];
    cudaMemcpy(h_result_cuda, d_newImage, newImageSize, cudaMemcpyDeviceToHost);

    // Reconstruct and save image
    CImg<unsigned char> image_out(newImageWidth, newImageHeight, 1, 3);
    for (int k = 0; k < 3; k++)
        for (int x = 0; x < newImageWidth; x++)
            for (int y = 0; y < newImageHeight; y++)
                image_out(x, y, 0, k) = (unsigned char)h_result_cuda[k * (newImageWidth * newImageHeight) + x * newImageHeight + y];

    image_out.normalize(0, 255);
    image_out.save(outputFile.c_str());
    cout << "Blurred image saved to " << outputFile << endl;

    // Free memory
    cudaFree(d_image);
    cudaFree(d_filter);
    cudaFree(d_newImage);
    delete[] h_image;
    delete[] h_filter;
    delete[] h_result_serial;
    delete[] h_result_cuda;

    return 0;
}
