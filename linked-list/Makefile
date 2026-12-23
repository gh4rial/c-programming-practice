CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g3

TARGET = exe/linked_list_test
SOURCES = test.c linked_list.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) linked_list.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
