CC = gcc
CFLAGS = -g -Wall -Wextra -std=gnu17 -pedantic -Isrc
TARGET = text_game
TEST_TARGET = test_runner
SRCDIR = src
SRCDIR2 = $(SRCDIR)

.PHONY: all clean run test check-locs debug-items

all: $(TARGET)

# Main game executable
$(TARGET): $(SRCDIR)/main.c $(SRCDIR)/game.c $(SRCDIR)/world.c $(SRCDIR)/parser.c
	$(CC) $(CFLAGS) -I$(SRCDIR) -o $@ $(SRCDIR)/main.c $(SRCDIR)/game.c $(SRCDIR)/world.c $(SRCDIR)/parser.c $(SRCDIR)/items.c

# Test suite (includes test_functions with all source files)
$(TEST_TARGET): $(SRCDIR)/game.c $(SRCDIR)/world.c $(SRCDIR)/parser.c tests/test_functions.c
	$(CC) $(CFLAGS) -I$(SRCDIR) -o $@ $(SRCDIR)/game.c $(SRCDIR)/world.c $(SRCDIR)/parser.c tests/test_functions.c

# Quick location check (debug tool)
check-locs: $(SRCDIR)/world.c $(SRCDIR)/game.h
	gcc $(CFLAGS) -I$(SRCDIR) -o src/check_loc1 $(SRCDIR)/world.c -lpthread

# Item distribution debug
debug-items: $(SRCDIR)/world.c $(SRCDIR)/game.h
	gcc $(CFLAGS) -I$(SRCDIR) -o src/debug_items $(SRCDIR)/world.c -lpthread

clean:
	rm -f $(TARGET) $(TEST_TARGET) src/check_loc1 src/debug_items

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)
