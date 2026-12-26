#include <stdbool.h>

#include "queue.h"

bool queue_init(Queue *queue)
{
    if (!queue) {
        return false;
    }

    return list_init(&queue->list);
}

void queue_destroy(Queue *queue)
{
    if (!queue) {
        return;
    }

    list_destroy(&queue->list);
}

bool queue_is_empty(const Queue *queue)
{
    if (!queue) {
        return false;
    }

    return !queue->list.size;
}

bool queue_enqueue(Queue *queue, long value)
{
    if (!queue) {
        return false;
    }

    return list_append(&queue->list, value);
}

bool queue_dequeue(Queue *queue, long *out)
{
    if (!queue || !out) {
        return false;
    }

    long val;
    if (!list_get(&queue->list, 0, &val)) {
        return false;
    }

    if (!list_remove(&queue->list, 0)) {
        return false;
    }

    *out = val;

    return true;
}

bool queue_peek(const Queue *queue, long *out)
{
    if (!queue || !out) {
        return false;
    }

    long val;
    if (!list_get(&queue->list, 0, &val)) {
        return false;
    }

    *out = val;

    return true;
}
