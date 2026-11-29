#ifndef QUEUE_H
#define QUEUE_H

#define QUEUE_CAPACITY 100
#define NAME_SIZE 50

typedef struct {
    char items[QUEUE_CAPACITY][NAME_SIZE];
    int front;
    int count;
} t_queue;

void queue_init(t_queue *queue);
int queue_enqueue(t_queue *queue, const char *name);
int queue_dequeue(t_queue *queue, char *name);
int queue_is_empty(t_queue *queue);
int queue_is_full(t_queue *queue);

#endif
