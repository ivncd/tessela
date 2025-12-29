CC := gcc
CFLAGS := -Wall -Wextra -Iinclude -g -MMD -MP

SRC_DIR := src
OBJ_DIR := build
BIN_DIR := bin
EXAMPLE_DIR := examples

SRCS := $(shell find $(SRC_DIR) -name '*.c')
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

TARGET := $(BIN_DIR)/app
EXAMPLE_TARGET := $(BIN_DIR)/test_example

.PHONY: all clean examples

all: $(TARGET)

examples: $(EXAMPLE_TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(OBJS) -o $@

$(EXAMPLE_TARGET): $(EXAMPLE_DIR)/test.c $(OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $< $(OBJS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

-include $(DEPS)
