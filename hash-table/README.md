# Hash Table (C)

A hash table implementation in C that maps string keys to `long` values.

The implementation uses **separate chaining** to handle hash collisions. Each bucket stores a linked list of key-value pairs.

## Features

- String keys and `long` values.
- Hashing using the djb2 algorithm.
- Collision resolution through separate chaining.
- Dynamic resizing when the load factor reaches 0.75.
- Updating existing keys without creating duplicate entries.
- Insertion, lookup, and removal operations.
- Proper memory management, including allocation failure handling.

## API

| Function | Description | Average Time Complexity |
|---|---|---|
| `ht_init()` | Initialises the hash table. | O(1) |
| `ht_destroy()` | Frees all allocated resources. | O(n + m) |
| `ht_insert()` | Inserts a key-value pair or updates an existing key. | O(1) amortized |
| `ht_get()` | Retrieves the value associated with a key. | O(1) |
| `ht_remove()` | Removes a key-value pair. | O(1) |

*Note: Lookup, insertion, and removal can take O(n) in the worst case when many keys collide. Here, n is the number of entries and m is the bucket capacity.*

## Implementation Details

### Hashing

The table uses the djb2 hash algorithm to calculate a hash value from each string key.

The resulting hash is mapped to a bucket using:

```c
index = hash_key(key) % table->capacity;
```

### Collision Resolution

Collisions are handled using separate chaining. Each bucket points to a linked list of nodes containing key-value pairs.

Multiple keys can therefore occupy the same bucket.

### Dynamic Resizing

The table starts with 16 buckets and doubles its capacity when the load factor reaches 0.75.

The load factor is calculated as:

```text
load factor = number of entries / number of buckets
```

During resizing, existing nodes are redistributed into the new bucket array using their recalculated bucket indices. Existing nodes and keys are reused rather than reallocated.

## Building and Running

Build the test executable using Make:

```bash
make
```

Run the tests:

```bash
./exe/hash_table_test
```

Clean generated executables:

```bash
make clean
```

## Testing

The test program checks:

- Initialisation and empty-table behaviour.
- Insertion and retrieval.
- Updating existing keys.
- Removal of entries.
- Handling of missing keys.
- Multiple resizes with 100 inserted entries.
- Retrieval and removal after resizing.
- Repeated destruction.

The tests exercise the public API rather than relying on internal implementation details.
