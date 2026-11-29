/*
Integrantes: Gabriel
*/
#include <stdio.h>
#include "ordered_list.h"

int main(void) {
    int capacity, value;
    printf("Tamanho inicial da lista: ");
    if (scanf("%d", &capacity) != 1) return 1;

    t_ordered_list *list = ordered_list_create(capacity);
    if (list == NULL) return 1;

    int values[] = {42, 7, 19, 3, 25, 7, 100, -5, 0, 60};
    for (int i = 0; i < 10; i++) {
        ordered_list_insert(list, values[i]);
        printf("Inseriu %d -> ", values[i]);
        ordered_list_print(list);
    }
    printf("Tamanho: %d | Capacidade: %d\n", ordered_list_size(list), ordered_list_capacity(list));

    printf("Posicao do 25: %d\n", ordered_list_search(list, 25));
    printf("Contem 50? %s\n", ordered_list_contains(list, 50) ? "sim" : "nao");

    if (ordered_list_first(list, &value)) printf("Primeiro: %d\n", value);
    if (ordered_list_last(list, &value)) printf("Ultimo: %d\n", value);
    if (ordered_list_get(list, 3, &value)) printf("Elemento na posicao 3: %d\n", value);

    ordered_list_remove(list, 7);
    printf("Removeu 7 -> ");
    ordered_list_print(list);

    ordered_list_remove_at(list, 0);
    printf("Removeu posicao 0 -> ");
    ordered_list_print(list);

    printf("Remover 999 (inexistente): %s\n", ordered_list_remove(list, 999) ? "ok" : "falhou");

    ordered_list_clear(list);
    printf("Apos limpar, vazia? %s\n", ordered_list_is_empty(list) ? "sim" : "nao");

    ordered_list_destroy(list);
    return 0;
}
