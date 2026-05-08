%%cu
#include <stdio.h>
#include <cuda.h>

#define N 4
#define TPB 2

__global__ void vecAdd(double *a, double *b, double *c, int n)
{
    int id = blockIdx.x * blockDim.x + threadIdx.x;

    if (id < n)
        c[id] = a[id] + b[id];
}

__global__ void matrixMultiplication(int *a, int *b, int *c, int n)
{
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    int sum = 0;

    if (row < n && col < n)
    {
        for (int i = 0; i < n; i++)
        {
            sum += a[row * n + i] * b[i * n + col];
        }

        c[row * n + col] = sum;
    }
}

int main()
{
    double h_a[N] = {1,2,3,4};
    double h_b[N] = {5,6,7,8};
    double h_c[N];

    double *d_a, *d_b, *d_c;

    cudaMalloc((void **)&d_a, N * sizeof(double));
    cudaMalloc((void **)&d_b, N * sizeof(double));
    cudaMalloc((void **)&d_c, N * sizeof(double));

    cudaMemcpy(d_a, h_a, N * sizeof(double), cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, h_b, N * sizeof(double), cudaMemcpyHostToDevice);

    vecAdd<<<1, N>>>(d_a, d_b, d_c, N);

    cudaMemcpy(h_c, d_c, N * sizeof(double), cudaMemcpyDeviceToHost);

    printf("Vector Addition:\n");

    for (int i = 0; i < N; i++)
        printf("%f ", h_c[i]);

    int h_mat1[N][N] = {
        {1,2,3,4},
        {5,6,7,8},
        {9,10,11,12},
        {13,14,15,16}
    };

    int h_mat2[N][N] = {
        {1,0,0,1},
        {0,1,1,0},
        {1,0,1,0},
        {0,1,0,1}
    };

    int h_result[N][N];

    int *d_mat1, *d_mat2, *d_result;

    cudaMalloc((void **)&d_mat1, N * N * sizeof(int));
    cudaMalloc((void **)&d_mat2, N * N * sizeof(int));
    cudaMalloc((void **)&d_result, N * N * sizeof(int));

    cudaMemcpy(d_mat1, h_mat1, N * N * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_mat2, h_mat2, N * N * sizeof(int), cudaMemcpyHostToDevice);

    dim3 threads(TPB, TPB);
    dim3 blocks(N / TPB, N / TPB);

    matrixMultiplication<<<blocks, threads>>>(d_mat1, d_mat2, d_result, N);

    cudaMemcpy(h_result, d_result, N * N * sizeof(int), cudaMemcpyDeviceToHost);

    printf("\nMatrix Multiplication:\n");

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%d ", h_result[i][j]);
        }

        printf("\n");
    }

    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);
    cudaFree(d_mat1);
    cudaFree(d_mat2);
    cudaFree(d_result);

    return 0;
}