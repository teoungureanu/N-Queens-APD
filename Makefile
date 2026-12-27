CC     ?= gcc
NVCC   ?= nvcc
CFLAGS ?= -O3 -std=c11 -Wall -Wextra -Iinclude

BUILD_DIR := build
SRC_DIR   := src
INC_DIR   := include

SERIAL_SRCS := $(SRC_DIR)/main.c $(SRC_DIR)/nqueens_serial.c
SERIAL_BIN  := $(BUILD_DIR)/nqueens_serial

.PHONY: all serial clean

all: serial

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

serial: $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SERIAL_SRCS) -o $(SERIAL_BIN)

clean:
	rm -rf $(BUILD_DIR)
