#  Linked List

A singly linked list implemented in C using heap memory allocation.

The implementation stores `long` integers and manages its own memory using `malloc`-family allocation functions.

A tail pointer and list size are maintained as well.

## Features

- Initialise an empty linked list.
- Append elements to the linked list.
- Retrieve elements by index.
- Retrieve index of element.
- Allocate nodes dynamically as elements are inserted.
- Maintain head and tail pointers for efficient insertion at either end.
- Release allocated memory.

## Implementation

The linked list is represented by the following structure:

```c
typedef struct {
    Node *head, *tail;
    size_t size;
} LinkedList;
```

- `head`: Pointer to the first element of the list.
- `tail`: Pointer to the last element of the list.
- `size`: Number of nodes currently stored.

## API

| Function | Description |
|---|---|
| `list_init()` | Initialises an empty list. |
| `list_append()` | Appends a node to the list. |
| `list_insert()` | Inserts a node at a specified index. |
| `list_search()` | Returns the index of the first occurrence of a specified value. |
| `list_get()` | Retrieves a value at a specified index. |
| `list_remove()` | Removes a node from the list. |
| `list_destroy()` | Releases allocated memory and resets the list. |

Functions that can fail return `false`; successful operations return `true`.

## Complexity

| Operation | Time complexity |
|---|---|
| Initialisation | O(1) |
| Append | O(1) |
| Insert | O(n) |
| Remove | O(n) |
| Get by index | O(n) |
| Search for value | O(n) |
| Destroy | O(n) |

Insertion and removal at the head are O(1). Appending is also O(1) because the list maintains a tail pointer. Operations at arbitrary indices require traversal and are O(n).

# Building and Running

Requires GCC or another C11-compatible compiler.

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g linked_list.c -o linked_list
./linked_list
```

On Windows:

```powershell
.\linked_list.exe
```

## Testing

The test program uses assertions to verify:

- Initialisation and initial state.
- Appending elements and maintaining size.
- Retrieval of stored values.
- Rejection of out-of-bounds access.
- Destruction and repeated destruction.
- Insertion and removal at different positions.
- Searching for existing, missing, and duplicate values.

Compile without defining `NDEBUG` so that assertions remain enabled.
