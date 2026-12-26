#include <stdio.h>
#include <stdlib.h>
#include <thread>
#include "CycleTimer.h"

typedef struct {
    float x0, x1; float y0, y1;
    unsigned int width; unsigned int height;
    int maxIterations; int* output;
    int threadId; int numThreads;
} WorkerArgs;

extern void mandelbrotSerial(
    float x0, float y0, float x1, float y1,
    int width, int height, int startRow, int numRows,
    int maxIterations, int output[]);

void workerThreadStart(WorkerArgs * const args) {
    double start = CycleTimer::currentSeconds();
    const int h = args->height, t = args->threadId, p = args->numThreads;
    static const int decomp = getenv("DECOMP") ? atoi(getenv("DECOMP")) : 1;

    if (decomp == 0) {                       // блоковая (плохая)
        int y0 = (int)((long long)h * t / p);
        int y1 = (int)((long long)h * (t+1) / p);
        mandelbrotSerial(args->x0, args->y0, args->x1, args->y1,
                         args->width, args->height, y0, y1-y0,
                         args->maxIterations, args->output);
    } else {                                 // чередование (хорошая)
        for (int y = t; y < h; y += p)
            mandelbrotSerial(args->x0, args->y0, args->x1, args->y1,
                             args->width, args->height, y, 1,
                             args->maxIterations, args->output);
    }

    double end = CycleTimer::currentSeconds();
    if (getenv("THREAD_TIMES"))
        printf("[thread %d]: %.3f ms\n", t, (end-start)*1000.0);
}

void mandelbrotThread(int numThreads, float x0, float y0, float x1, float y1,
                      int width, int height, int maxIterations, int output[]) {
    static constexpr int MAX_THREADS = 32;
    if (numThreads > MAX_THREADS) { fprintf(stderr,"Error: Max threads %d\n",MAX_THREADS); exit(1); }
    std::thread workers[MAX_THREADS];
    WorkerArgs args[MAX_THREADS];
    for (int i=0;i<numThreads;i++) {
        args[i].x0=x0; args[i].y0=y0; args[i].x1=x1; args[i].y1=y1;
        args[i].width=width; args[i].height=height;
        args[i].maxIterations=maxIterations; args[i].numThreads=numThreads;
        args[i].output=output; args[i].threadId=i;
    }
    for (int i=1;i<numThreads;i++) workers[i]=std::thread(workerThreadStart,&args[i]);
    workerThreadStart(&args[0]);
    for (int i=1;i<numThreads;i++) workers[i].join();
}
