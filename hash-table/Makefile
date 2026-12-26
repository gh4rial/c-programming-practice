CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g3

TARGET = exe/hash_table_test
SOURCES = test.c hash_table.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) hash_table.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
