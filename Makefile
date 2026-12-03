CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Isrc
TARGET = build/deadlock-detectives
SOURCES = src/main.c src/input.c src/validation.c src/banker.c src/detection.c

.PHONY: all run clean test
all:
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: all
	./$(TARGET)

test: all
	./tests/run_tests.sh

clean:
	rm -rf build
