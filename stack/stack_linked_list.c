#include "../linked-list/linked_list.h"
#include "stack.h"

bool stack_init(Stack *stack)
{
    if (!stack) return false;

    return list_init(&stack->list);
}

void stack_destroy(Stack *stack)
{
    if (!stack) {
        return;
    }

    list_destroy(&stack->list);
}

bool stack_is_empty(const Stack *stack)
{
    if (!stack) {
        return false;
    }

    return stack->list.size == 0;
}

bool stack_push(Stack *stack, long value)
{
    if (!stack) {
        return false;
    }

    return list_insert(&stack->list, 0, value);
}

bool stack_pop(Stack *stack, long *out)
{
    if (!stack || !out) {
        return false;
    }

    if (stack_is_empty(stack)) {
        return false;
    }

    long val;

    if (!list_get(&stack->list, 0, &val)) {
        return false;
    }

    if (!list_remove(&stack->list, 0)) {
        return false;
    }

    *out = val;

    return true;
}

bool stack_peek(const Stack *stack, long *out)
{
    if (!stack || !out) {
        return false;
    }

    if (stack_is_empty(stack)) {
        return false;
    }

    return list_get(&stack->list, 0, out);
}
