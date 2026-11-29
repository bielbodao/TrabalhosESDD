/*
A estrategia faz sentido e foi implementada.
A pilha e usada porque substitui a pilha de chamadas da recursao: cada particao pendente e guardada
como um par de indices (inicio, fim) para ser processada depois.
Apos o particionamento, os indices da particao maior sao empilhados antes dos da particao menor.
Como a pilha e LIFO, a particao menor e desempilhada e processada primeiro. Cada particao que fica
esperando na pilha tem pelo menos o dobro do tamanho da que esta sendo processada, por isso nunca ha
mais que log2(n) particoes empilhadas ao mesmo tempo, e o tamanho da pilha e O(log(n)).
*/
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static int partition(int *array, int start, int end) {
    int pivot = array[end];
    int i = start - 1;
    for (int j = start; j < end; j++)
        if (array[j] <= pivot)
            swap(&array[++i], &array[j]);
    swap(&array[i + 1], &array[end]);
    return i + 1;
}

static void push_range(t_stack *stack, int start, int end) {
    if (start >= end) return;
    stack_push(stack, start);
    stack_push(stack, end);
}

static int stack_capacity_for(int n) {
    int levels = 1;
    while (n > 1) {
        n /= 2;
        levels++;
    }
    return 2 * (levels + 1);
}

void quick_sort(int *array, int n) {
    t_stack *stack = stack_create(stack_capacity_for(n));
    int start, end;
    push_range(stack, 0, n - 1);
    while (!stack_is_empty(stack)) {
        stack_pop(stack, &end);
        stack_pop(stack, &start);
        int p = partition(array, start, end);
        if (p - start > end - p) {
            push_range(stack, start, p - 1);
            push_range(stack, p + 1, end);
        } else {
            push_range(stack, p + 1, end);
            push_range(stack, start, p - 1);
        }
    }
    stack_destroy(stack);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    int *array = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
        scanf("%d", &array[i]);
    quick_sort(array, n);
    for (int i = 0; i < n; i++)
        printf(i ? " %d" : "%d", array[i]);
    printf("\n");
    free(array);
    return 0;
}
