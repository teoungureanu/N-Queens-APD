#include "cli.h"
#include "nqueens_serial.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// parses a base-10 integer cleanly
static int parse_int(const char *str, int *out_val) {
    if (str == NULL || *str == '\0') {
        return -1;
    }

    errno = 0;
    char *end = NULL;
    long val = strtol(str, &end, 10);

    if (errno != 0 || end == str || *end != '\0') {
        return -1;
    }
    if (val < INT_MIN || val > INT_MAX) {
        return -1;
    }

    *out_val = (int)val;
    return 0;
}

const char *nqueens_mode_name(NQueensMode mode) {
    switch (mode) {
        case NQUEENS_MODE_SERIAL:
            return "serial";
        case NQUEENS_MODE_CUDA:
            return "cuda";
        default:
            return "unknown";
    }
}

void nqueens_print_usage(const char *prog_name) {
    printf("Usage: %s [options] [N]\n\n", prog_name);
    printf("Options:\n");
    printf("  -n, --size <N>        board size (1..%d, default: 8)\n", NQUEENS_MAX_N);
    printf("  -m, --mode <mode>     solver mode: serial | cuda (default: serial)\n");
    printf("  -t, --time            show execution time (default)\n");
    printf("      --no-time         hide execution time\n");
    printf("      --csv             output as csv: mode,n,solutions,time_ms\n");
    printf("  -h, --help            show this help message\n");
}

int nqueens_parse_args(int argc, char *argv[], NQueensConfig *config) {
    // initialize defaults
    config->n = 8;
    config->mode = NQUEENS_MODE_SERIAL;
    config->show_time = 1;
    config->csv_output = 0;
    config->show_help = 0;

    int positional_n_set = 0;

    for (int i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0) {
            config->show_help = 1;
            return 0;
        } else if (strcmp(arg, "-n") == 0 || strcmp(arg, "--size") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: %s requires a value.\n", arg);
                return -1;
            }
            if (parse_int(argv[++i], &config->n) != 0) {
                fprintf(stderr, "Error: invalid board size '%s'.\n", argv[i]);
                return -1;
            }
        } else if (strcmp(arg, "-m") == 0 || strcmp(arg, "--mode") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: %s requires a value.\n", arg);
                return -1;
            }
            const char *mode_str = argv[++i];
            if (strcmp(mode_str, "serial") == 0) {
                config->mode = NQUEENS_MODE_SERIAL;
            } else if (strcmp(mode_str, "cuda") == 0) {
                config->mode = NQUEENS_MODE_CUDA;
            } else {
                fprintf(stderr, "Error: unknown mode '%s' (expected 'serial' or 'cuda').\n", mode_str);
                return -1;
            }
        } else if (strcmp(arg, "-t") == 0 || strcmp(arg, "--time") == 0) {
            config->show_time = 1;
        } else if (strcmp(arg, "--no-time") == 0) {
            config->show_time = 0;
        } else if (strcmp(arg, "--csv") == 0) {
            config->csv_output = 1;
        } else if (arg[0] == '-') {
            fprintf(stderr, "Error: unknown option '%s'.\n", arg);
            return -1;
        } else {
            // allow a single positional board size for convenience
            if (positional_n_set) {
                fprintf(stderr, "Error: unexpected positional argument '%s'.\n", arg);
                return -1;
            }
            if (parse_int(arg, &config->n) != 0) {
                fprintf(stderr, "Error: invalid board size '%s'.\n", arg);
                return -1;
            }
            positional_n_set = 1;
        }
    }

    // validate board size range
    if (config->n <= 0 || config->n > NQUEENS_MAX_N) {
        fprintf(stderr, "Error: board size N must be between 1 and %d.\n", NQUEENS_MAX_N);
        return -1;
    }

    return 0;
}
