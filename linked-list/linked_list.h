#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Node Node;

struct Node {
    long value;
    Node *next;
};

typedef struct {
    Node *head, *tail;
    size_t size;
} LinkedList;

bool list_init(LinkedList *list);
bool list_append(LinkedList *list, long value);
bool list_get(const LinkedList *list, size_t pos, long *out);
bool list_remove(LinkedList *list, size_t pos);
bool list_insert(LinkedList *list, size_t pos, long value);
bool list_search(const LinkedList *list, long value, size_t *out_index);
void list_destroy(LinkedList *list);

#endif // LINKED_LIST_H
