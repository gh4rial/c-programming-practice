# Queue (C)

A queue implementation in C, following the **FIFO (First In, First Out)** principle. Elements are removed in the same order in which they were inserted.

This exercise implements a queue using two different underlying data structures:

- **Array-backed queue:** Uses a dynamically allocated circular buffer. The buffer grows when it becomes full.
- **Linked-list-backed queue:** Uses a singly linked list, with the head as the front and the tail as the rear.

Both implementations expose the same public API and are tested using the same test program.

## Operations

| Function | Description | Time Complexity |
|---|---|---|
| `queue_init()` | Initializes an empty queue. | O(1) |
| `queue_destroy()` | Frees the queue's resources. | O(n) |
| `queue_enqueue()` | Adds an element to the rear. | O(1) amortized (array), O(1) (linked list) |
| `queue_dequeue()` | Removes and returns the front element. | O(1) |
| `queue_peek()` | Reads the front element without removing it. | O(1) |
| `queue_is_empty()` | Checks whether the queue is empty. | O(1) |

## Building and Running

The Makefile builds separate test executables for both implementations.

```bash
make
```

Run the tests:

```bash
./exe/queue_array_test
./exe/queue_linked_test
```

To remove the generated executables:

```bash
make clean
```

## Implementation Notes

### Circular Array

The array-backed implementation maintains:

- `front`: Index of the front element.
- `size`: Number of elements currently stored.
- `capacity`: Total allocated slots.

The rear insertion position is calculated using circular indexing, allowing the queue to reuse slots freed by dequeue operations. When the buffer becomes full, its capacity is increased.

### Linked List

The linked-list implementation uses the head as the front and the tail as the rear.

- Enqueue appends a node to the tail.
- Dequeue removes the head node.
- Peek reads the head node without removing it.

Maintaining both head and tail pointers allows enqueue and dequeue operations to run in constant time.

## Testing

Both implementations use the same test program to verify:

- Initialization and empty-queue behaviour.
- Enqueue and dequeue operations.
- FIFO ordering.
- Peek behaviour.
- Emptying the queue.
- Safe repeated destruction.

The tests focus on externally observable behaviour rather than implementation-specific details.
