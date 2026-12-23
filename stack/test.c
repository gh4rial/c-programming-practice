#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "stack.h"

/*
void assert_stack_contents(const Stack *stack, const long expected[], size_t count)
{
    assert(stack->arr.capacity >= stack->arr.size);
    assert(stack->arr.size == count);

    for (size_t i = 0; i < count; i++) {
        assert(stack->arr.data[i] == expected[i]);
    }
}

void test_stack_init(void)
{
    Stack stack;

    assert(stack_init(&stack));
    assert(stack.arr.size == 0);
}

void test_stack_destroy(void)
{
    Stack stack;

    assert(stack_init(&stack));
    assert(stack.arr.size == 0);

    assert(stack_push(&stack, 10));
    assert(stack.arr.size == 1);
    assert(stack.arr.data[0] == 10);

    stack_destroy(&stack);
    assert(!stack.arr.data);
    assert(stack.arr.size == 0);
    assert(stack.arr.capacity == 0);

    stack_destroy(&stack);
}

void test_stack_push(void)
{
    Stack stack;
    const long expected[] = {10, 20, 30, 40};

    assert(stack_init(&stack));
    assert_stack_contents(&stack, expected, 0);

    assert(stack_push(&stack, 10));
    assert_stack_contents(&stack, expected, 1);

    assert(stack_push(&stack, 20));
    assert(stack_push(&stack, 30));
    assert(stack_push(&stack, 40));
    assert_stack_contents(&stack, expected, 4);

    assert(!stack_push(NULL, 10));

    stack_destroy(&stack);
}

void test_stack_pop(void)
{
    Stack stack;
    const long expected[] = {10, 20, 30, 40};
    long value;

    assert(stack_init(&stack));

    assert(!stack_pop(&stack, &value));

    assert(stack_push(&stack, 10));
    assert(stack_push(&stack, 20));
    assert(stack_push(&stack, 30));
    assert(stack_push(&stack, 40));
    assert_stack_contents(&stack, expected, 4);

    assert(stack_pop(&stack, &value));
    assert_stack_contents(&stack, expected, 3);
    assert(value == 40);

    assert(stack_pop(&stack, &value));
    assert(stack_pop(&stack, &value));
    assert_stack_contents(&stack, expected, 1);
    assert(value == 20);

    assert(stack_pop(&stack, &value));
    assert(value == 10);
    assert(stack.arr.size == 0);

    assert(!stack_pop(&stack, &value));

    assert(!stack_pop(NULL, &value));
    assert(!stack_pop(&stack, NULL));

    stack_destroy(&stack);
}

void test_stack_peek(void)
{
    Stack stack;
    long value;

    assert(stack_init(&stack));
    assert(!stack_peek(&stack, &value));

    assert(stack_push(&stack, 10));
    assert(stack_push(&stack, 20));

    assert(stack_peek(&stack, &value));
    assert(value == 20);
    assert(stack.arr.size == 2);

    stack_destroy(&stack);
}

void test_stack_is_empty(void)
{
    Stack stack;

    assert(stack_init(&stack));
    assert(stack_is_empty(&stack));

    assert(stack_push(&stack, 10));
    assert(!stack_is_empty(&stack));

    assert(stack_pop(&stack, &(long){0}));
    assert(stack_is_empty(&stack));

    stack_destroy(&stack);
}
*/

void test_stack_order(void)
{
    Stack stack;
    long value;

    assert(stack_init(&stack));

    assert(stack_push(&stack, 10));
    assert(stack_push(&stack, 20));
    assert(stack_push(&stack, 30));

    assert(stack_pop(&stack, &value) && value == 30);
    assert(stack_pop(&stack, &value) && value == 20);
    assert(stack_pop(&stack, &value) && value == 10);

    assert(stack_is_empty(&stack));

    stack_destroy(&stack);
}

int main(void)
{
    /*
    test_stack_init();
    test_stack_push();
    test_stack_pop();
    test_stack_peek();
    test_stack_is_empty();
    test_stack_destroy();
    */

    test_stack_order();

    printf("All tests pass\n");

    return 0;
}
