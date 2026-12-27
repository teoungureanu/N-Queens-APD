#if !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#endif

#include "timer.h"

#ifdef _WIN32
#include <windows.h>

// query high-resolution windows performance counter
double nqueens_now_sec(void) {
    static LARGE_INTEGER freq = {0};
    LARGE_INTEGER counter;

    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }

    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)freq.QuadPart;
}
#else
#include <time.h>

// use monotonic clock so system time adjustments do not skew measurements
double nqueens_now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}
#endif
