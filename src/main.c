#include "cli.h"
#include "nqueens_serial.h"
#include "timer.h"

#include <stdio.h>

int main(int argc, char *argv[]) {
    NQueensConfig config;

    // parse and validate command-line options
    if (nqueens_parse_args(argc, argv, &config) != 0) {
        fprintf(stderr, "Run '%s --help' for usage.\n", argv[0]);
        return 1;
    }

    if (config.show_help) {
        nqueens_print_usage(argv[0]);
        return 0;
    }

    // cuda backend is not enabled in this serial build
    if (config.mode == NQUEENS_MODE_CUDA) {
        fprintf(stderr, "CUDA NOT ENABLED YET\n");
        return 1;
    }

    // run solver and measure elapsed time
    double t_start = nqueens_now_sec();
    unsigned long long solutions = nqueens_solve_serial(config.n);
    double elapsed_ms = (nqueens_now_sec() - t_start) * 1000.0;

    // format output according to cli flags
    if (config.csv_output) {
        printf("%s,%d,%llu,%.4f\n", nqueens_mode_name(config.mode), config.n, solutions, elapsed_ms);
    } else if (config.show_time) {
        printf("N-Queens (%s) | N = %d | Solutions = %llu | Time = %.4f ms\n", nqueens_mode_name(config.mode), config.n, solutions, elapsed_ms);
    } else {
        printf("N-Queens (%s) | N = %d | Solutions = %llu\n", nqueens_mode_name(config.mode), config.n, solutions);
    }

    return 0;
}
