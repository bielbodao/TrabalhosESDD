#include <stdlib.h>
#include "stack.h"

struct t_stack {
    int *items;
    int top;
    int capacity;
};

t_stack *stack_create(int capacity) {
    t_stack *stack = malloc(sizeof(t_stack));
    if (stack == NULL) return NULL;
    stack->items = malloc(capacity * sizeof(int));
    if (stack->items == NULL) {
        free(stack);
        return NULL;
    }
    stack->top = 0;
    stack->capacity = capacity;
    return stack;
}

void stack_destroy(t_stack *stack) {
    free(stack->items);
    free(stack);
}

int stack_push(t_stack *stack, int value) {
    if (stack->top == stack->capacity) return 0;
    stack->items[stack->top++] = value;
    return 1;
}

int stack_pop(t_stack *stack, int *value) {
    if (stack->top == 0) return 0;
    *value = stack->items[--stack->top];
    return 1;
}

int stack_is_empty(t_stack *stack) {
    return stack->top == 0;
}
