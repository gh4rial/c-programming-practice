#ifndef STACK_H
#define STACK_H

#ifdef STACK_USE_LINKED_LIST
    #include "../linked-list/linked_list.h"

    typedef struct {
        LinkedList list;
    } Stack;
#else
    #include "../dynamic-array/dynamic_array.h"

    typedef struct {
        DynamicArray arr;
    } Stack;
#endif

bool stack_init(Stack *stack);
void stack_destroy(Stack *stack);
bool stack_push(Stack *stack, long value);
bool stack_pop(Stack *stack, long *out);
bool stack_peek(const Stack *stack, long *out);
bool stack_is_empty(const Stack *stack);

#endif // STACK_H
