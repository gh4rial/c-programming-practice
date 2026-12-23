# Stack

A stack implemented in C, backed by either a dynamic array or a linked list.

The implementation stores `long` integers.

## Features

- Initialise an empty stack.
- Push elements on the stack.
- Pop elements from the stack.
- Peek elements from the stack.
- Check whether stack is empty.
- Destroy and clean up the stack.

## Implementation

The stack is represented by either of the two following structures:

```c
typedef struct {
    DynamicArray arr;
} Stack;
```

- `arr`: Dynamic array that the stack uses internally.

```c
typedef struct {
    LinkedList list;
} Stack;
```

- `list`: Linked list that the stack uses internally.

## API

| Function | Description |
|---|---|
| `stack_init()` | Initialises an empty stack. |
| `stack_push()` | Pushes a value onto the stack. |
| `stack_pop()` | Removes and returns a value from the top of the stack. |
| `stack_peek()` | Returns a value without removing it from the top of the stack. |
| `stack_is_empty()` | Checks if the stack is empty. |
| `stack_destroy()` | Cleans up the stack. |

Functions that can fail return `false`; successful operations return `true`.

## Building and Running

Requires GCC or another C11-compatible compiler and Make.

```bash
make
./exe/stack_array_test
./exe/stack_linked_list_test
```

On Windows:

```powershell
mingw32-make
.\exe\stack_array_test.exe
.\exe\stack_linked_list_test.exe
```
