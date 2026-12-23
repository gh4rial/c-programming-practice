CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g3

.PHONY: all clean

all: exe/stack_array_test exe/stack_linked_list_test

exe/stack_array_test: test.c stack_array.c ../dynamic-array/dynamic_array.c
	$(CC) $(CFLAGS) test.c stack_array.c ../dynamic-array/dynamic_array.c -o $@

exe/stack_linked_list_test: test.c stack_linked_list.c ../linked-list/linked_list.c
	$(CC) $(CFLAGS) -DSTACK_USE_LINKED_LIST test.c stack_linked_list.c ../linked-list/linked_list.c -o $@

clean:
	rm -f exe/stack_array_test exe/stack_linked_list_test
