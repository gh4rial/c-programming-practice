# Dynamic Array

A dynamically resizable array implemented in C using heap memory allocation.

The implementation stores `long` integers and manages its own memory using `malloc`-family allocation functions.

## Features

- Initialise an empty dynamic array.
- Append elements to the array.
- Retrieve elements by index.
- Explicitly reserve additional capacity.
- Automatically grow capacity when appending elements.
- Release allocated memory.

## Implementation

The array is represented by the following structure:

```c
typedef struct {
    long *data;
    size_t size;
    size_t capacity;
} DynamicArray;
```

- `data`: Pointer to the allocated memory.
- `size`: Number of elements currently stored.
- `capacity`: Number of elements that can be stored without reallocating.

### Capacity growth

The array starts with a default capacity of 8 elements when its first allocation is required.

When additional capacity is needed, the allocation grows geometrically, doubling its capacity where possible.

This gives append operations an amortized time complexity of **O(1)**.

## API

| Function | Description |
|---|---|
| `da_init()` | Initialises an empty array. |
| `da_reserve()` | Ensures that the array has at least the requested capacity. |
| `da_append()` | Appends an element to the array. |
| `da_get()` | Retrieves an element at a specified index. |
| `da_destroy()` | Releases allocated memory and resets the array. |

Functions that can fail return `false`; successful operations return `true`.

## Complexity

| Operation | Time complexity |
|---|---|
| Initialisation | O(1) |
| Append | O(1) amortized, O(n) worst case |
| Get by index | O(1) |
| Reserve | O(n) worst case |
| Destroy | O(1) |

## Building and Running

Requires GCC or another C11-compatible compiler.

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g dynamic_array.c -o dynamic_array
./dynamic_array
```

On Windows:

```powershell
.\dynamic_array.exe
```

## Testing

The test program uses assertions to verify:

- Initialisation and initial state.
- Appending elements and maintaining size/capacity.
- Retrieval of stored values.
- Rejection of out-of-bounds access.
- Explicit capacity reservation without losing existing elements.
- Destruction and repeated destruction.

Compile without defining `NDEBUG` so that assertions remain enabled.

## Limitations

- Stores only `long` values.
- Does not support copying or transferring ownership of an existing array.
- The caller must initialise the array before using it and must not shallow-copy an initialised `DynamicArray`.
