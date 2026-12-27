#include "nqueens_serial.h"

#include <stdint.h>

 // recursively explores possible queen placements row by row with bitmasks
static unsigned long long backtrack(uint32_t cols, uint32_t diag1, uint32_t diag2, uint32_t all_cols) {
    if (cols == all_cols) {
        return 1ULL;
    }

    unsigned long long solutions = 0ULL;
    uint32_t available = all_cols & ~(cols | diag1 | diag2);

    while (available != 0U) {
        /* Isolate lowest set bit (portable unsigned two's complement). */
        uint32_t bit = available & (~available + 1U);
        available ^= bit;

        solutions += backtrack(cols | bit, (diag1 | bit) << 1U, (diag2 | bit) >> 1U, all_cols);
    }

    return solutions;
}

unsigned long long nqueens_solve_serial(int n) {
    if (n <= 0 || n > NQUEENS_MAX_N) {
        return 0ULL;
    }

    uint32_t all_cols;
    if (n == NQUEENS_MAX_N) {
        all_cols = 0xFFFFFFFFU;
    } else {
        all_cols = (1U << (unsigned)n) - 1U;
    }


    return backtrack(0U, 0U, 0U, all_cols);
}
