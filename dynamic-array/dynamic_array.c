#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "dynamic_array.h"

#define DEFAULT_ARRAY_CAPACITY 8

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
