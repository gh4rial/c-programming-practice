#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "dynamic_array.h"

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
