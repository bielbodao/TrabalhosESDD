/*
Integrantes: Gabriel

1. Indique o(s) ponto(s) forte(s) e fraco(s) de uma lista ordenada, justificando-os.
Ponto forte: a busca e rapida, pois como os elementos estao ordenados e possivel usar busca binaria, O(log n).
Tambem e direto obter o menor e o maior elemento (primeira e ultima posicao), O(1).
Ponto fraco: a insercao e a remocao sao custosas, O(n), pois e preciso deslocar elementos para manter a ordem.

2. Descreva a estrategia utilizada para o aumento de memoria quando o usuario deseja inserir mais itens que o alocado previamente.
Quando a lista esta cheia, a capacidade e dobrada com realloc. Assim o custo de realocacao fica diluido
entre as insercoes (custo amortizado O(1) por insercao) e o numero de realocacoes e pequeno.
*/
#include <stdio.h>
#include <stdlib.h>
#include "ordered_list.h"

struct t_ordered_list {
    int *items;
    int size;
    int capacity;
};

t_ordered_list *ordered_list_create(int capacity) {
    t_ordered_list *list = malloc(sizeof(t_ordered_list));
    if (list == NULL) return NULL;
    if (capacity < 1) capacity = 1;
    list->items = malloc(capacity * sizeof(int));
    if (list->items == NULL) {
        free(list);
        return NULL;
    }
    list->size = 0;
    list->capacity = capacity;
    return list;
}

void ordered_list_destroy(t_ordered_list *list) {
    if (list == NULL) return;
    free(list->items);
    free(list);
}

static int grow(t_ordered_list *list) {
    int new_capacity = list->capacity * 2;
    int *items = realloc(list->items, new_capacity * sizeof(int));
    if (items == NULL) return 0;
    list->items = items;
    list->capacity = new_capacity;
    return 1;
}

static int lower_bound(t_ordered_list *list, int value) {
    int low = 0, high = list->size;
    while (low < high) {
        int mid = (low + high) / 2;
        if (list->items[mid] < value) low = mid + 1;
        else high = mid;
    }
    return low;
}

int ordered_list_insert(t_ordered_list *list, int value) {
    if (list->size == list->capacity && !grow(list)) return 0;
    int pos = lower_bound(list, value);
    for (int i = list->size; i > pos; i--)
        list->items[i] = list->items[i - 1];
    list->items[pos] = value;
    list->size++;
    return 1;
}

int ordered_list_remove_at(t_ordered_list *list, int index) {
    if (index < 0 || index >= list->size) return 0;
    for (int i = index; i < list->size - 1; i++)
        list->items[i] = list->items[i + 1];
    list->size--;
    return 1;
}

int ordered_list_remove(t_ordered_list *list, int value) {
    return ordered_list_remove_at(list, ordered_list_search(list, value));
}

int ordered_list_search(t_ordered_list *list, int value) {
    int pos = lower_bound(list, value);
    if (pos < list->size && list->items[pos] == value) return pos;
    return -1;
}

int ordered_list_contains(t_ordered_list *list, int value) {
    return ordered_list_search(list, value) != -1;
}

int ordered_list_get(t_ordered_list *list, int index, int *value) {
    if (index < 0 || index >= list->size) return 0;
    *value = list->items[index];
    return 1;
}

int ordered_list_first(t_ordered_list *list, int *value) {
    return ordered_list_get(list, 0, value);
}

int ordered_list_last(t_ordered_list *list, int *value) {
    return ordered_list_get(list, list->size - 1, value);
}

int ordered_list_size(t_ordered_list *list) {
    return list->size;
}

int ordered_list_capacity(t_ordered_list *list) {
    return list->capacity;
}

int ordered_list_is_empty(t_ordered_list *list) {
    return list->size == 0;
}

void ordered_list_clear(t_ordered_list *list) {
    list->size = 0;
}

void ordered_list_print(t_ordered_list *list) {
    printf("[");
    for (int i = 0; i < list->size; i++)
        printf(i ? ", %d" : "%d", list->items[i]);
    printf("]\n");
}
