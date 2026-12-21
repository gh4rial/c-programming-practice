#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_ARRAY_CAPACITY 8

typedef struct {
    long *data;
    size_t size;
    size_t capacity;
} DynamicArray;

bool da_reserve(DynamicArray *arr, size_t new_capacity)
{
    if (!arr) {
        return false;
    }

    if (new_capacity <= arr->capacity) {
        return true;
    }

    size_t arr_capacity = arr->capacity ? arr->capacity : DEFAULT_ARRAY_CAPACITY;

    while (arr_capacity < new_capacity) {
        if (arr_capacity > SIZE_MAX/2) {
            arr_capacity = new_capacity;
            break;
        }

        arr_capacity *= 2;
    }

    if (arr_capacity > SIZE_MAX/sizeof *arr->data) {
        return false;
    }

    long *arr_data = realloc(arr->data, arr_capacity * sizeof *arr->data);
    if (!arr_data) {
        return false;
    }

    arr->data = arr_data;
    arr->capacity = arr_capacity;

    return true;
}

bool da_init(DynamicArray *arr)
{
    if (!arr) {
        return false;
    }

    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;

    return true;
}

bool da_append(DynamicArray *arr, long value)
{
    if (!arr) {
        return false;
    }

    if (arr->size >= arr->capacity) {
        if (arr->size == SIZE_MAX) {
            return false;
        }

        if (!da_reserve(arr, arr->size + 1)) {
            return false;
        }
    }

    arr->data[arr->size++] = value;

    return true;
}

bool da_get(const DynamicArray *arr, size_t index, long *out)
{
    if (!arr || !out) {
        return false;
    }

    if (index >= arr->size) {
        return false;
    }

    *out = arr->data[index];

    return true;
}

void da_destroy(DynamicArray *arr)
{
    if (!arr) {
        return;
    }

    free(arr->data); // free(NULL) is defined so no NULL check required
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

int main(void)
{
    DynamicArray arr;
    assert(da_init(&arr));

    assert(arr.data == NULL);
    assert(arr.size == 0);
    assert(arr.capacity == 0);

    for (size_t i = 0; i < 20; i++) {
        assert(da_append(&arr, (long)i*10));
    }

    assert(arr.size == 20);
    assert(arr.capacity >= arr.size);

    for (size_t i = 0; i < 20; i++) {
        long value;
        assert(da_get(&arr, i, &value));
        assert(value == (long)i * 10);
    }

    long tmp;
    size_t idx;

    idx = 0;
    assert(da_get(&arr, idx, &tmp));
    printf("Index %zu: %ld\n", idx, tmp);

    idx = 9;
    assert(da_get(&arr, idx, &tmp));
    printf("Index %zu: %ld\n", idx, tmp);

    idx = 19;
    assert(da_get(&arr, idx, &tmp));
    printf("Index %zu: %ld\n", idx, tmp);

    idx = 20;
    assert(!da_get(&arr, idx, &tmp));

    size_t old_size = arr.size;
    assert(da_reserve(&arr, 42));
    assert(arr.capacity >= 42);
    assert(arr.size == old_size);

    size_t old_capacity = arr.capacity;
    assert(da_reserve(&arr, 10));
    assert(arr.capacity == old_capacity);

    da_destroy(&arr);

    assert(arr.data == NULL);
    assert(arr.size == 0);
    assert(arr.capacity == 0);

    da_destroy(&arr);

    return 0;
}
