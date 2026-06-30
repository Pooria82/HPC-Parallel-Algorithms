#define _USE_MATH_DEFINES
#define cimg_display 0
#ifdef _WIN32
#include "cimg\CImg.h"
#endif
#ifdef linux
#include "cimg/CImg.h"
#endif
#include <iostream>
#include <cmath>
#include <omp.h>

using namespace cimg_library;
using namespace std;

double **getGaussian(int height, int width, double sigma)
{
    double **filter;
    double sum = 0.0;
    int i, j;

    filter = new double *[height];
    for (int i = 0; i < height; i++)
        filter[i] = new double[width];

    for (i = 0; i < height; i++)
        for (j = 0; j < width; j++)
        {
            filter[i][j] = exp(-(i * i + j * j) / (2 * sigma * sigma)) / (2 * M_PI * sigma * sigma);
            sum += filter[i][j];
        }

    for (i = 0; i < height; i++)
        for (j = 0; j < width; j++)
            filter[i][j] /= sum;

    return filter;
}

double ***applyFilter(double ***image, double **filter, int width, int height, int filterWidth, int filterHeight, int numThreads)
{

    int newImageHeight = height - filterHeight + 1;
    int newImageWidth = width - filterWidth + 1;

    double ***newImage;
    newImage = new double **[3];
    for (int i = 0; i < 3; i++)
    {
        newImage[i] = new double *[newImageWidth];
        for (int j = 0; j < newImageWidth; j++)
        {
            newImage[i][j] = new double[newImageHeight];
            // Initialize to zero
            for (int k = 0; k < newImageHeight; k++)
                newImage[i][j][k] = 0.0;
        }
    }

    #pragma omp parallel for collapse(3) schedule(dynamic) num_threads(numThreads)
    for (int d = 0; d < 3; d++)
        for (int i = 0; i < newImageWidth; i++)
            for (int j = 0; j < newImageHeight; j++)
                for (int h = i; h < i + filterWidth; h++)
                    for (int w = j; w < j + filterHeight; w++)
                        newImage[d][i][j] += filter[h - i][w - j] * image[d][h][w];

    return newImage;
}

void freeImage(double ***img, int width, int height)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < width; j++)
            delete[] img[i][j];
        delete[] img[i];
    }
    delete[] img;
}

int main(int argc, char const *argv[])
{
    string inputFile = "img/input/jpg/input.jpg";
    string outputFile = "img/output/bmp/input.bmp";
    if (argc >= 3) {
        inputFile = argv[1];
        outputFile = argv[2];
    }

    //Read input image
    CImg<unsigned char> originalImage(inputFile.c_str());
    /*
      For store RGB image data in 3d double array
      kernel[k][x][y]
      Dimension 1 (K): for Red Blue Green (RGB) spectrum
      Dimension 2 (x): pixels of image in width
      Dimension 3 (y): pixels of image in height
    */
    double ***kernel;

    int width = originalImage.width();
    int height = originalImage.height();

    cout << "Image size: " << width << " x " << height << endl;

    //Memory Allocation for kernel
    kernel = new double **[3];
    for (int i = 0; i < 3; i++)
    {
        kernel[i] = new double *[width];
        for (int j = 0; j < width; j++)
            kernel[i][j] = new double[height];
    }

    //Copy input image to kernel
    #pragma omp parallel for collapse(3) schedule(dynamic)
    for (int k = 0; k < 3; k++)
        for (int x = 0; x < width; x++)
            for (int y = 0; y < height; y++)
                kernel[k][x][y] = originalImage(x, y, 0, k);

    /*---*/
    int filterHeight = 25;
    int filterWidth = 25;

    // Pre-compute the Gaussian filter (same for all iterations)
    double **gaussianFilter = getGaussian(filterHeight, filterWidth, 10.0);

    cout << "Filter size: " << filterWidth << " x " << filterHeight << endl;
    cout << "Sigma: 10.0" << endl;
    cout << "============================================" << endl;

    // Benchmark loop: run with 1 to max_num_threads threads
    int max_num_threads = 20;
    cout << "Max threads available: " << max_num_threads << endl;
    cout << "============================================" << endl;

    double serial_time = 0.0;

    for (int i = 1; i <= max_num_threads; i++)
    {
        double start_t = omp_get_wtime();

        // Apply Gaussian blur filter with i threads
        double ***result = applyFilter(kernel, gaussianFilter, width, height, filterWidth, filterHeight, i);

        double end_t = omp_get_wtime();
        double elapsed = end_t - start_t;

        if (i == 1)
            serial_time = elapsed;

        double speedup = serial_time / elapsed;

        cout << "Thread num: " << i
             << "\tTime: " << elapsed << " s"
             << "\tSpeedup: " << speedup << "x" << endl;

        // Save the last result (with max threads) as the output image
        if (i == max_num_threads)
        {
            int bluredImageHeight = height - filterHeight + 1;
            int bluredImageWidth = width - filterWidth + 1;
            //Create CImg object for convert double kernel to RGB image
            CImg<unsigned char> image(bluredImageWidth, bluredImageHeight, 1, 3);

            //Copy blured image to image object
            #pragma omp parallel for collapse(3) schedule(dynamic)
            for (int k = 0; k < 3; k++)
                for (int x = 0; x < bluredImageWidth; x++)
                    for (int y = 0; y < bluredImageHeight; y++)
                        image(x, y, 0, k) = (unsigned char)result[k][x][y];

            image.normalize(0, 255);
            // Save blurred image to file
            image.save(outputFile.c_str());
            cout << "============================================" << endl;
            cout << "Blurred image saved to " << outputFile << endl;
        }

        // Free result memory for all iterations except the last (already used)
        freeImage(result, width - filterWidth + 1, height - filterHeight + 1);
    }

    // Free original kernel memory
    freeImage(kernel, width, height);

    // Free Gaussian filter memory
    for (int i = 0; i < filterHeight; i++)
        delete[] gaussianFilter[i];
    delete[] gaussianFilter;

    return 0;
}
