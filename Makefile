CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = text_game
SRCDIR = src

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRCDIR)/main.c $(SRCDIR)/game.c $(SRCDIR)/world.c $(SRCDIR)/parser.c
	$(CC) $(CFLAGS) -I$(SRCDIR) -o $@ $^

clean:
	rm -f $(TARGET) $(OBJECTS)

run: $(TARGET)
	./$(TARGET)
