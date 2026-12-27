#include "nqueens_serial.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int n = 8;
    if (argc >= 2) {
        n = atoi(argv[1]);
    }

    if (n <= 0 || n > NQUEENS_MAX_N) {
        fprintf(stderr, "Error: board size N must be between 1 and %d.\n",
                NQUEENS_MAX_N);
        return 1;
    }

    unsigned long long solutions = nqueens_solve_serial(n);
    printf("N-Queens (serial) | N = %d | Solutions = %llu\n", n, solutions);

    return 0;
}
