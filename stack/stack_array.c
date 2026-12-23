#include <stdio.h>

#include "../dynamic-array/dynamic_array.h"
#include "stack.h"

bool stack_init(Stack *stack)
{
    if (!stack) {
        return false;
    }

    return da_init(&stack->arr);
}

void stack_destroy(Stack *stack) {
    if (!stack) {
        return;
    }

    da_destroy(&stack->arr);
}

bool stack_push(Stack *stack, long value)
{
    if (!stack) {
        return false;
    }

    return da_append(&stack->arr, value);
}

bool stack_pop(Stack *stack, long *out)
{
    if (!stack || !out) {
        return false;
    }

    if (stack->arr.size == 0) {
        return false;
    }

    *out = stack->arr.data[stack->arr.size-1];
    stack->arr.size--;

    return true;
}

bool stack_peek(const Stack *stack, long *out)
{
    if (!stack || !out) {
        return false;
    }

    if (stack->arr.size == 0) {
        return false;
    }

    *out = stack->arr.data[stack->arr.size-1];
    return true;
}

// can't differentiate between non-empty stack and NULL stack
bool stack_is_empty(const Stack *stack) {
    if (!stack) {
        return false;
    }
    return stack->arr.size == 0;
}
