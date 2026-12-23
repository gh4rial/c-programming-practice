#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "linked_list.h"

bool list_append(LinkedList *list, long value)
{
    if (!list) {
        return false;
    }

    if (list->size == SIZE_MAX) {
        // checking overflow early to prevent modification of list
        return false;
    }

    Node *new_node = malloc(sizeof *new_node);
    if (!new_node) {
        return false;
    }

    new_node->value = value;
    new_node->next = NULL;

    if (!list->head) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }

    list->size++;

    return true;
}

bool list_init(LinkedList *list)
{
    if (!list) {
        return false;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return true;
}

void list_destroy(LinkedList *list)
{
    if (!list) {
        return;
    }

    Node *tmp;
    for (Node *p = list->head; p != NULL; p = tmp) {
        tmp = p->next;
        free(p);
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

bool list_get(const LinkedList *list, size_t pos, long *out)
{
    if (!list || !out) {
        return false;
    }

    if (pos >= list->size) {
        return false;
    }

    Node *curr = list->head;

    for (size_t i = 0; i < pos; i++) {
        curr = curr->next;
    }

    *out = curr->value;

    return true;
}

bool list_remove(LinkedList *list, size_t pos)
{
    if (!list) {
        return false;
    }

    if (pos >= list->size) {
        return false;
    }

    Node *curr = list->head;
    Node *prev = NULL;

    for (size_t i = 0; i < pos; i++) {
        prev = curr;
        curr = curr->next;
    }

    if (prev) {
        prev->next = curr->next;
    } else {
        list->head = list->head->next;
    }

    if (curr == list->tail) {
        list->tail = prev;
    }

    list->size--;
    free(curr);

    return true;
}

bool list_insert(LinkedList *list, size_t pos, long value)
{
    if (!list) {
        return false;
    }

    if (pos > list->size) {
        return false;
    }

    if (pos == list->size) {
        return list_append(list, value);
    }

    if (list->size == SIZE_MAX) {
        return false;
    }

    Node *prev = NULL;
    Node *curr = list->head;

    for (size_t i = 0; i < pos; i++) {
        prev = curr;
        curr = curr->next;
    }

    Node *new_node = malloc(sizeof *new_node);
    if (!new_node) {
        return false;
    }

    new_node->value = value;
    new_node->next = curr;

    if (!prev) {
        list->head = new_node;
    } else {
        prev->next = new_node;
    }

    list->size++;

    return true;
}

bool list_search(const LinkedList *list, long value, size_t *out_index)
{
    if (!list || !out_index) {
        return false;
    }

    size_t i = 0;
    for (const Node *p = list->head; p != NULL; p = p->next) {
        if (p->value == value) {
            *out_index = i;
            return true;
        }

        i++;
    }

    return false;
}
