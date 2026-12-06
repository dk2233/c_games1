# Makefile for building and running unit tests

CC = gcc
CFLAGS = -Wall -Wextra -g -I. -I../src
LDFLAGS = 

# Source files to compile (EXCLUDE main.c to avoid duplicate main definition)
SRCS = ../src/game.c ../src/world.c ../src/parser.c

# Test source
TEST_SRCS = test_functions.c

# Test executable
TEST_TARGET = test_text_game

all: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRCS) $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(TEST_TARGET) *~

run: $(TEST_TARGET)
	./$(TEST_TARGET)

.PHONY: all clean run
