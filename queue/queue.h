#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

#ifdef QUEUE_USE_LINKED_LIST
    #include "../linked-list/linked_list.h"

    typedef struct {
        LinkedList list;
    } Queue;
#else
    typedef struct {
        long *data;
        size_t size;
        size_t capacity;
        size_t front;
    } Queue;
#endif

bool queue_init(Queue *queue);
void queue_destroy(Queue *queue);

bool queue_enqueue(Queue *queue, long value);
bool queue_dequeue(Queue *queue, long *out);
bool queue_peek(const Queue *queue, long *out);
bool queue_is_empty(const Queue *queue);

#endif // QUEUE_H
