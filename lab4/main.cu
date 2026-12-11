#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <string>
#include <iomanip>
#include <cuda_runtime.h>

__global__ void matMulKernel(const int* A, const int* B, int* C, int N) {
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    if (row < N && col < N) {
        long long s = 0;
        for (int k = 0; k < N; ++k)
            s += static_cast<long long>(A[row * N + k]) * B[k * N + col];
        C[row * N + col] = static_cast<int>(s);
    }
}

static bool readMat(const std::string& f, std::vector<int>& d, int& N) {
    std::ifstream in(f);
    if (!in) return false;
    in >> N;
    d.resize((size_t)N * N);
    for (auto& v : d) if (!(in >> v)) return false;
    return true;
}

static void writeMat(const std::string& f, const std::vector<int>& d, int N) {
    std::ofstream out(f);
    out << N << '\n';
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) out << d[(size_t)i*N+j] << ' ';
        out << '\n';
    }
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0]
                  << " <A> <B> <C> [block_x] [block_y]\n";
        return 1;
    }
    int bx = 16, by = 16;
    if (argc >= 5) bx = std::stoi(argv[4]);
    if (argc >= 6) by = std::stoi(argv[5]);

    std::vector<int> hA, hB; int N;
    if (!readMat(argv[1], hA, N)) { std::cerr << "read A fail\n"; return 1; }
    if (!readMat(argv[2], hB, N)) { std::cerr << "read B fail\n"; return 1; }
    std::vector<int> hC((size_t)N*N);
    size_t bytes = (size_t)N * N * sizeof(int);

    int *dA, *dB, *dC;
    cudaMalloc(&dA, bytes); cudaMalloc(&dB, bytes); cudaMalloc(&dC, bytes);
    cudaMemcpy(dA, hA.data(), bytes, cudaMemcpyHostToDevice);
    cudaMemcpy(dB, hB.data(), bytes, cudaMemcpyHostToDevice);

    dim3 block(bx, by);
    dim3 grid((N + bx - 1)/bx, (N + by - 1)/by);

    cudaEvent_t t0, t1;
    cudaEventCreate(&t0); cudaEventCreate(&t1);

    auto wall0 = std::chrono::high_resolution_clock::now();
    cudaEventRecord(t0);
    matMulKernel<<<grid, block>>>(dA, dB, dC, N);
    cudaEventRecord(t1);
    cudaEventSynchronize(t1);
    auto wall1 = std::chrono::high_resolution_clock::now();

    float kernelMs = 0; cudaEventElapsedTime(&kernelMs, t0, t1);
    double wallMs = std::chrono::duration<double, std::milli>(wall1 - wall0).count();

    cudaMemcpy(hC.data(), dC, bytes, cudaMemcpyDeviceToHost);
    writeMat(argv[3], hC, N);

    std::cout << "N=" << N << " block=" << bx << "x" << by
              << " kernel=" << std::fixed << std::setprecision(4)
              << kernelMs/1000.0 << "s wall=" << wallMs/1000.0 << "s\n";
    std::cout << "RESULT_CSV," << N << "," << bx << "x" << by
              << "," << kernelMs/1000.0 << "," << wallMs/1000.0 << "\n";

    cudaFree(dA); cudaFree(dB); cudaFree(dC);
    return 0;
}
