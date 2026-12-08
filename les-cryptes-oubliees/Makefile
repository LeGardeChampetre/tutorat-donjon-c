CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
LDLIBS = -lncurses
TARGET = cryptes
SOURCES = main.c game.c ui.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

%.o: %.c game.h
	$(CC) $(CFLAGS) -c $< -o $@

ui.o: ui.h
main.o: ui.h

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
