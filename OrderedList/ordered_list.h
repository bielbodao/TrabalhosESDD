#ifndef ORDERED_LIST_H
#define ORDERED_LIST_H

typedef struct t_ordered_list t_ordered_list;

t_ordered_list *ordered_list_create(int capacity);
void ordered_list_destroy(t_ordered_list *list);
int ordered_list_insert(t_ordered_list *list, int value);
int ordered_list_remove(t_ordered_list *list, int value);
int ordered_list_remove_at(t_ordered_list *list, int index);
int ordered_list_search(t_ordered_list *list, int value);
int ordered_list_contains(t_ordered_list *list, int value);
int ordered_list_get(t_ordered_list *list, int index, int *value);
int ordered_list_first(t_ordered_list *list, int *value);
int ordered_list_last(t_ordered_list *list, int *value);
int ordered_list_size(t_ordered_list *list);
int ordered_list_capacity(t_ordered_list *list);
int ordered_list_is_empty(t_ordered_list *list);
void ordered_list_clear(t_ordered_list *list);
void ordered_list_print(t_ordered_list *list);

#endif
