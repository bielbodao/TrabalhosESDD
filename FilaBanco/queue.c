#include <string.h>
#include "queue.h"

void queue_init(t_queue *queue) {
    queue->front = 0;
    queue->count = 0;
}

int queue_enqueue(t_queue *queue, const char *name) {
    if (queue_is_full(queue)) return 0;
    int rear = (queue->front + queue->count) % QUEUE_CAPACITY;
    strcpy(queue->items[rear], name);
    queue->count++;
    return 1;
}

int queue_dequeue(t_queue *queue, char *name) {
    if (queue_is_empty(queue)) return 0;
    strcpy(name, queue->items[queue->front]);
    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    queue->count--;
    return 1;
}

int queue_is_empty(t_queue *queue) {
    return queue->count == 0;
}

int queue_is_full(t_queue *queue) {
    return queue->count == QUEUE_CAPACITY;
}
