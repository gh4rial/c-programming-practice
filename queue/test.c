#include <assert.h>
#include <stdio.h>

#include "queue.h"

int main(void)
{
    Queue queue;
    long value;

    assert(queue_init(&queue));

    assert(queue_is_empty(&queue));
    assert(!queue_dequeue(&queue, &value));

    assert(queue_enqueue(&queue, 10));
    assert(queue_enqueue(&queue, 20));
    assert(queue_enqueue(&queue, 30));
    assert(queue_enqueue(&queue, 40));

    assert(queue_peek(&queue, &value));
    assert(value == 10);

    assert(queue_dequeue(&queue, &value));
    assert(value == 10);

    assert(queue_enqueue(&queue, 50));
    assert(queue_enqueue(&queue, 60));
    assert(!queue_is_empty(&queue));
    assert(queue_dequeue(&queue, &value));
    assert(value == 20);
    assert(queue_dequeue(&queue, &value));
    assert(value == 30);
    assert(queue_dequeue(&queue, &value));
    assert(value == 40);
    assert(queue_dequeue(&queue, &value));
    assert(value == 50);
    assert(queue_dequeue(&queue, &value));
    assert(value == 60);

    assert(queue_is_empty(&queue));
    queue_destroy(&queue);
    queue_destroy(&queue);

    printf("All tests pass\n");

    return 0;
}
