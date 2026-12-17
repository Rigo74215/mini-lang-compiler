CC = gcc
CFLAGS = -Wall -Wextra -g
SRC = $(wildcard src/*.c)
TARGET = minic

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) output/*.o output/*.asm output/program

.PHONY: all clean
