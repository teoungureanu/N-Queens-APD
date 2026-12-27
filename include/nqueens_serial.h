#ifndef NQUEENS_SERIAL_H
#define NQUEENS_SERIAL_H

// maximum board size
#define NQUEENS_MAX_N 32


 //counts total number of different N-queens solutions, using a single CPU thread
 //returns 0 for invalid board size
unsigned long long nqueens_solve_serial(int n);

#endif
