# N-Queens Problem: CUDA Parallel Implementation

## Overview

This repository contains a **CUDA** parallel implementation of the classical **N-Queens problem**, developed as a university lab project for Parallel and Distributed Algorithms (APD).

The goal of the problem is to count the total number of distinct ways to place $N$ queens on an $N \times N$ chessboard so that no two queens attack each other (sharing a row, column, or diagonal).

The project includes:
- A **serial baseline** implementation used for correctness verification and speedup measurement.
- A **CUDA parallel implementation** that distributes independent subtrees of the search space across GPU threads.
- **Experimental benchmarks and analysis** evaluating performance across increasing board sizes ($N$) and different GPU parallelism configurations.

---

## Project Details 
- **Author:** Ungureanu Teodor-Andrei
- **University / Faculty:** University Politehnica Timisoara - AC
- **Course:** Algoritmi Paraleli si Distribuiti
- **Group / Section:** 3rd year, 1.2 TI

---

## Build & Usage

TODO

## Experimental Results & Analysis

TODO

## Team

- Ungureanu Teodor-Andrei - CUDA: N-Queens
- Guran-Busoi Emanuel - MPI: Job Dispatcher
- Bente Rares-Alexandru - POSIX: Matrix Multiplication
- 4th member
