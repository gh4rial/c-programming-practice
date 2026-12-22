#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE(arr) (sizeof arr/sizeof arr[0])

typedef struct Node Node;

struct Node {
    long value;
    Node *next;
};

typedef struct {
    Node *head, *tail;
    size_t size;
} LinkedList;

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

void assert_list_contents(const LinkedList *list, const long expected[], size_t expected_size)
{
    assert(list);
    assert(list->size == expected_size);

    if (!expected_size) {
        assert(!list->head);
        assert(!list->tail);
        return;
    }

    assert(list->head);
    assert(list->tail);
    assert(!list->tail->next);

    Node *curr = list->head;
    for (size_t i = 0; i < expected_size; i++) {
        assert(curr);
        assert(curr->value == expected[i]);

        if (i == expected_size - 1) {
            assert(curr == list->tail);
        }

        curr = curr->next;
    }

    assert(!curr);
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

void test_list_init(void)
{
    LinkedList list;

    assert(list_init(&list));

    assert(!list.head);
    assert(!list.tail);
    assert(list.size == 0);

    list_destroy(&list);

    assert(!list.head);
    assert(!list.tail);
    assert(list.size == 0);
}

void populate_list(LinkedList *list, const long values[], size_t count)
{
    assert(list_init(list));

    for (size_t i = 0; i < count; i++) {
        assert(list_append(list, values[i]));
    }
}

void test_list_append(void)
{
    LinkedList list;
    const long expected[] = {42, 69, 100, 200, 300};

    assert(list_init(&list));

    for (size_t i = 0; i < 5; i++) {
        assert(list_append(&list, expected[i]));
        assert_list_contents(&list, expected, i+1);
    }

    list_destroy(&list);
}

void test_list_remove(void)
{
    LinkedList list;

    const long single[] = {42};
    populate_list(&list, single, 1);

    assert(list_remove(&list, 0));
    assert_list_contents(&list, single, 0);
    list_destroy(&list);

    const long values[] = {10, 20, 30, 40, 50};
    const long after_head[] = {20, 30, 40, 50};

    populate_list(&list, values, 5);
    assert(list_remove(&list, 0));
    assert_list_contents(&list, after_head, 4);
    list_destroy(&list);

    const long after_middle[] = {10, 20, 40, 50};

    populate_list(&list, values, 5);
    assert(list_remove(&list, 2));
    assert_list_contents(&list, after_middle, 4);
    list_destroy(&list);

    const long after_tail[] = {10, 20, 30, 40};

    populate_list(&list, values, 5);
    assert(list_remove(&list, 4));
    assert_list_contents(&list, after_tail, 4);
    list_destroy(&list);

    const long after_append[] = {10, 20, 30, 40, 99};

    populate_list(&list, values, 5);
    assert(list_remove(&list, 4));
    assert(list_append(&list, 99));
    assert_list_contents(&list, after_append, 5);
    list_destroy(&list);

    populate_list(&list, values, 5);
    assert(!list_remove(&list, 5));
    assert_list_contents(&list, values, 5);
    list_destroy(&list);

    assert(!list_remove(NULL, 0));
}

void test_list_get(void)
{
    LinkedList list;
    const long expected[] = {42, 69, 100, 200, 300};
    long value;

    populate_list(&list, expected, 0);
    assert_list_contents(&list, expected, 0);
    assert(!list_get(&list, 0, &value));
    list_destroy(&list);

    populate_list(&list, expected, ARRAY_SIZE(expected));
    assert(!list_get(NULL, 0, &value));
    assert(!list_get(&list, 0, NULL));

    assert(list_get(&list, 0, &value));
    assert(value == 42);

    assert(list_get(&list, 2, &value));
    assert(value == 100);

    assert(list_get(&list, 4, &value));
    assert(value == 300);

    assert(!list_get(&list, 7, &value));

    assert_list_contents(&list, expected, 5);

    list_destroy(&list);
}

void test_list_destroy(void)
{
    LinkedList list;

    const long values[] = {1, 2, 3, 4};
    populate_list(&list, values, ARRAY_SIZE(values));
    assert_list_contents(&list, values, ARRAY_SIZE(values));

    list_destroy(&list);
    assert_list_contents(&list, values, 0);

    list_destroy(&list);
    assert_list_contents(&list, values, 0);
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

void test_list_insert(void)
{
    LinkedList list;

    const long values[] = {10, 20, 30, 40, 50};

    const long after_insert_beginning[] = {0, 10, 20, 30, 40, 50};
    populate_list(&list, values, ARRAY_SIZE(values));
    assert(list_insert(&list, 0, 0));
    assert_list_contents(&list, after_insert_beginning, ARRAY_SIZE(after_insert_beginning));
    list_destroy(&list);

    const long after_insert_end[] = {10, 20, 30, 40, 50, 60};
    populate_list(&list, values, ARRAY_SIZE(values));
    assert(list_insert(&list, 5, 60));
    assert_list_contents(&list, after_insert_end, ARRAY_SIZE(after_insert_end));
    list_destroy(&list);

    const long after_insert_middle[] = {10, 20, 30, 35, 40, 50};
    populate_list(&list, values, ARRAY_SIZE(values));
    assert(list_insert(&list, 3, 35));
    assert_list_contents(&list, after_insert_middle, ARRAY_SIZE(after_insert_middle));
    list_destroy(&list);

    const long after_insert_empty[] = {42};
    populate_list(&list, values, 0);
    assert(list_insert(&list, 0, 42));
    assert_list_contents(&list, after_insert_empty, ARRAY_SIZE(after_insert_empty));
    list_destroy(&list);

    populate_list(&list, values, 0);
    assert(!list_insert(&list, 5, 10));

    populate_list(&list, values, ARRAY_SIZE(values));
    assert(!list_insert(&list, 6, 60));
    assert_list_contents(&list, values, ARRAY_SIZE(values));
    list_destroy(&list);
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

void test_list_search(void)
{
    LinkedList list;
    const long values[] = {10, 20, 30, 20, 50};
    size_t index;

    populate_list(&list, values, ARRAY_SIZE(values));

    assert(list_search(&list, 30, &index));
    assert(index == 2);

    assert(list_search(&list, 20, &index));
    assert(index == 1); // First occurrence.

    assert(!list_search(&list, 99, &index));

    assert(!list_search(&list, 10, NULL));
    assert(!list_search(NULL, 10, &index));

    list_destroy(&list);
}

int main(void)
{
    test_list_init();
    test_list_append();
    test_list_get();
    test_list_remove();
    test_list_destroy();
    test_list_insert();
    test_list_search();

    printf("All tests pass\n");

    return 0;
}
