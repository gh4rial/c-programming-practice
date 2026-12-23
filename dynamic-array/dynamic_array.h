#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    long *data;
    size_t size;
    size_t capacity;
} DynamicArray;

bool da_init(DynamicArray *arr);
bool da_reserve(DynamicArray *arr, size_t new_capacity);
bool da_append(DynamicArray *arr, long value);
bool da_get(const DynamicArray *arr, size_t index, long *out);
void da_destroy(DynamicArray *arr);

#endif // DYNAMIC_ARRAY_H
