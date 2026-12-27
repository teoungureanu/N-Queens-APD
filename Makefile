# N-Queens CUDA Lab Project — Makefile
# Supports Linux / WSL / MinGW (serial C target now; CUDA target added in Phase 2)

CC     ?= gcc
NVCC   ?= nvcc
CFLAGS ?= -O3 -std=c11 -Wall -Wextra -Iinclude

BUILD_DIR := build
SRC_DIR   := src
INC_DIR   := include

SERIAL_SRCS := $(SRC_DIR)/main.c $(SRC_DIR)/nqueens_serial.c $(SRC_DIR)/cli.c $(SRC_DIR)/timer.c
SERIAL_BIN  := $(BUILD_DIR)/nqueens_serial

.PHONY: all serial clean

all: serial

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

serial: $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SERIAL_SRCS) -o $(SERIAL_BIN)

clean:
	rm -rf $(BUILD_DIR)
