#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include "CycleTimer.h"

typedef struct {
    float x0, x1, y0, y1;
    unsigned int width, height;
    int maxIterations;
    int* output;
    int threadId, numThreads;
    const char* mode;
} WorkerArgs;

extern void mandelbrotSerial(
    float x0, float y0, float x1, float y1,
    int width, int height,
    int startRow, int numRows,
    int maxIterations, int output[]);

void workerThreadStart(WorkerArgs* const args) {
    double tStart = CycleTimer::currentSeconds();
    int height = static_cast<int>(args->height);
    int tid = args->threadId;
    int n = args->numThreads;
    const char* m = args->mode;

    if (std::strcmp(m, "two") == 0) {
        int mid = height / 2;
        int startRow = (tid == 0) ? 0 : mid;
        int numRows  = (tid == 0) ? mid : (height - mid);
        if (numRows > 0)
            mandelbrotSerial(args->x0, args->y0, args->x1, args->y1,
                args->width, args->height, startRow, numRows,
                args->maxIterations, args->output);
    } else if (std::strcmp(m, "block") == 0) {
        int base = height / n;
        int rem  = height % n;
        int startRow = tid * base + std::min(tid, rem);
        int numRows  = base + (tid < rem ? 1 : 0);
        if (numRows > 0)
            mandelbrotSerial(args->x0, args->y0, args->x1, args->y1,
                args->width, args->height, startRow, numRows,
                args->maxIterations, args->output);
    } else {
        for (int row = tid; row < height; row += n)
            mandelbrotSerial(args->x0, args->y0, args->x1, args->y1,
                args->width, args->height, row, 1,
                args->maxIterations, args->output);
    }
    double tEnd = CycleTimer::currentSeconds();
    std::printf("  [thread %d] elapsed: %.3f ms\n", tid, (tEnd - tStart) * 1000.0);
}

void mandelbrotThread(
    int numThreads, const char* mode,
    float x0, float y0, float x1, float y1,
    int width, int height,
    int maxIterations, int output[])
{
    static constexpr int MAX_THREADS = 32;
    if (numThreads < 1 || numThreads > MAX_THREADS) {
        std::fprintf(stderr, "numThreads must be in [1..%d]\n", MAX_THREADS);
        std::exit(1);
    }
    std::thread workers[MAX_THREADS];
    WorkerArgs args[MAX_THREADS];
    for (int i = 0; i < numThreads; ++i) {
        args[i] = {x0, x1, y0, y1,
                   (unsigned int)width, (unsigned int)height,
                   maxIterations, output, i, numThreads, mode};
    }
    for (int i = 1; i < numThreads; ++i)
        workers[i] = std::thread(workerThreadStart, &args[i]);
    workerThreadStart(&args[0]);
    for (int i = 1; i < numThreads; ++i)
        workers[i].join();
}
