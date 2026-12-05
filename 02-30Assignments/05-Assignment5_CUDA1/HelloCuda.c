// general header files
#include <stdio.h>
#include <stdlib.h>

// cuda header file declarations
#include <cuda.h>

// global variable declaration

// host arrays
float* hostInput1 = NULL;
float* hostInput2 = NULL;
float* hostOutput = NULL;

// device arrays
float* deviceInput1 = NULL;
float* deviceInput2 = NULL;
float* deviceOutput = NULL;

const int iNumberOfArrayElements = 5;

// cuda kernel definition
__global__ void vecAddGPU(float* in1, float* in2, float* out, int len)
{
    // code
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len)
    {
        out[i] = in1[i] + in2[i];
    }
}

// entry point function
int main(void)
{
    // function declarations
    void cleanup(void);

    // variable declarations
    int size = iNumberOfArrayElements * sizeof(float);
    cudaError_t result = cudaSuccess;

    // code

    // host memory allocation
    hostInput1 = (float*)malloc(size);

    if (hostInput1 == NULL)
    {
        printf("Host memory allocation is failed for hostInput1 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    hostInput2 = (float*)malloc(size);

    if (hostInput2 == NULL)
    {
        printf("Host memory allocation is failed for hostInput2 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    hostOutput = (float*)malloc(size);

    if (hostOutput == NULL)
    {
        printf("Host memory allocation is failed for hostOutput array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // filling values into host arrays
    hostInput1[0] = 101.0;
    hostInput1[1] = 102.0;
    hostInput1[2] = 103.0;
    hostInput1[3] = 104.0;
    hostInput1[4] = 105.0;

    hostInput2[0] = 201.0;
    hostInput2[1] = 202.0;
    hostInput2[2] = 203.0;
    hostInput2[3] = 204.0;
    hostInput2[4] = 205.0;

    // device memory allocation
    result = cudaMalloc((void**)&deviceInput1, size);

    if (result != cudaSuccess)
    {
        printf("Device memory allocation is failed for deviceInput1 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    result = cudaMalloc((void**)&deviceInput2, size);

    if (result != cudaSuccess)
    {
        printf("Device memory allocation is failed for deviceInput2 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    result = cudaMalloc((void**)&deviceOutput, size);

    if (result != cudaSuccess)
    {
        printf("Device memory allocation is failed for deviceOutput array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // copying data from host input arrays to device input arrays
    result = cudaMemcpy(deviceInput1, hostInput1, size, cudaMemcpyHostToDevice);

    if (result != cudaSuccess)
    {
        printf("Host to device data copy is failed for deviceInput1 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    result = cudaMemcpy(deviceInput2, hostInput2, size, cudaMemcpyHostToDevice);

    if (result != cudaSuccess)
    {
        printf("Host to device data copy is failed for deviceInput2 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // grid and block configuration
    dim3 dimGrid = dim3(iNumberOfArrayElements, 1, 1);
    dim3 dimBlock = dim3(1, 1, 1);

    // cuda kernel for vector addition
    vecAddGPU << <dimGrid, dimBlock >> > (
        deviceInput1,
        deviceInput2,
        deviceOutput,
        iNumberOfArrayElements
        );

    // copy data from device array into host array
    result = cudaMemcpy(hostOutput, deviceOutput, size, cudaMemcpyDeviceToHost);

    if (result != cudaSuccess)
    {
        printf("Device to host data copy is failed for hostOutput array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // vector addition on host
    for (int i = 0; i < iNumberOfArrayElements; i++)
    {
        printf(
            "%f + %f = %f\n",
            hostInput1[i],
            hostInput2[i],
            hostOutput[i]
        );
    }

    // cleanup
    cleanup();

    return 0;
}

void cleanup(void)
{
    if (deviceOutput)
    {
        cudaFree(deviceOutput);
        deviceOutput = NULL;
    }

    if (deviceInput2)
    {
        cudaFree(deviceInput2);
        deviceInput2 = NULL;
    }

    if (deviceInput1)
    {
        cudaFree(deviceInput1);
        deviceInput1 = NULL;
    }

    if (hostOutput)
    {
        free(hostOutput);
        hostOutput = NULL;
    }

    if (hostInput2)
    {
        free(hostInput2);
        hostInput2 = NULL;
    }

    if (hostInput1)
    {
        free(hostInput1);
        hostInput1 = NULL;
    }
}

// local function declarations
// memory allocation for host/cpu arrays
// initialization of host arrays
// device memory allocation of device arrays
// copying data from host input arrays to device input arrays
// grid and block configuration
// call to cuda kernel
// getting output data from device output to host output
// displaying the result
// call to cleanup
// definition of cleanup function