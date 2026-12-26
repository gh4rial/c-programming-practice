#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"

#define DEFAULT_QUEUE_CAPACITY 4

bool queue_init(Queue *queue)
{
    if (!queue) {
        return false;
    }

    queue->data = NULL;
    queue->size = 0;
    queue->capacity = 0;
    queue->front = 0;

    return true;
}

bool queue_enqueue(Queue *queue, long value)
{
    if (!queue) {
        return false;
    }

    if (queue->size == SIZE_MAX) {
        return false;
    }

    if (queue->size >= queue->capacity) {
        size_t new_capacity;
        size_t max_capacity = SIZE_MAX/sizeof *queue->data;

        if (queue->capacity == max_capacity) {
            return false;
        }

        if (!queue->capacity) {
            new_capacity = (max_capacity < DEFAULT_QUEUE_CAPACITY) ? max_capacity : DEFAULT_QUEUE_CAPACITY;
        } else if (queue->capacity > max_capacity/2) {
            new_capacity = max_capacity;
        } else {
            new_capacity = queue->capacity*2;
        }

        if (queue->front > new_capacity - queue->capacity) {
            return false;
        }

        long *new_data = realloc(queue->data, new_capacity*sizeof *queue->data);
        if (!new_data) {
            return false;
        }

        queue->data = new_data;

        if (queue->front) {
            memmove(&queue->data[queue->capacity], &queue->data[0], queue->front*sizeof *queue->data);
        }

        queue->capacity = new_capacity;
    }

    size_t rear;
    size_t distance_to_end = queue->capacity - queue->front;

    if (queue->size >= distance_to_end) {
        rear = queue->size - distance_to_end;
    } else {
        rear = queue->front + queue->size;
    }

    queue->data[rear] = value;
    queue->size++;

    return true;
}

bool queue_dequeue(Queue *queue, long *out)
{
    if (!queue || !out) {
        return false;
    }

    if (!queue->size) {
        return false;
    }

    *out = queue->data[queue->front];

    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;

    return true;
}

bool queue_peek(const Queue *queue, long *out)
{
    if (!queue || !out) {
        return false;
    }

    if (!queue->size) {
        return false;
    }

    *out = queue->data[queue->front];

    return true;
}

bool queue_is_empty(const Queue *queue)
{
    if (!queue) {
        return false;
    }

    return !queue->size;
}

void queue_destroy(Queue *queue)
{
    if (!queue) {
        return;
    }

    free(queue->data);
    queue->data = NULL;
    queue->size = 0;
    queue->capacity = 0;
    queue->front = 0;
}
