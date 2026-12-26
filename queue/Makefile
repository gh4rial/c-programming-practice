CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g3

.PHONY: all clean

all: exe/queue_array_test exe/queue_list_test

exe/queue_array_test: test.c queue_array.c
	$(CC) $(CFLAGS) test.c queue_array.c -o $@

exe/queue_list_test: test.c queue_list.c ../linked-list/linked_list.c
	$(CC) $(CFLAGS) -DQUEUE_USE_LINKED_LIST test.c queue_list.c ../linked-list/linked_list.c -o $@

clean:
	rm -f exe/test
