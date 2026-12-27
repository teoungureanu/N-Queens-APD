#ifndef NQUEENS_CLI_H
#define NQUEENS_CLI_H

typedef enum {
    NQUEENS_MODE_SERIAL = 0,
    NQUEENS_MODE_CUDA = 1
} NQueensMode;

typedef struct {
    int n;
    NQueensMode mode;
    int show_time;
    int csv_output;
    int show_help;
} NQueensConfig;

// prints cmd usage instructions
void nqueens_print_usage(const char *prog_name);

// returns string name for a solver mode
const char *nqueens_mode_name(NQueensMode mode);

// parses cli arguments into config
// returns 0 on success
int nqueens_parse_args(int argc, char *argv[], NQueensConfig *config);

#endif 
