CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g3

TARGET = exe/dynamic_array_test
SOURCES = test.c dynamic_array.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) dynamic_array.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
