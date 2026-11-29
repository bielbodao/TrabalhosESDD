#ifndef STACK_H
#define STACK_H

typedef struct t_stack t_stack;

t_stack *stack_create(int capacity);
void stack_destroy(t_stack *stack);
int stack_push(t_stack *stack, int value);
int stack_pop(t_stack *stack, int *value);
int stack_is_empty(t_stack *stack);

#endif
