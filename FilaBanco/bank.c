#include <stdio.h>
#include "queue.h"

static int call_next(t_queue *priority, t_queue *general, int *priority_streak, char *name) {
    if (!queue_is_empty(priority) && (*priority_streak < 3 || queue_is_empty(general))) {
        (*priority_streak)++;
        return queue_dequeue(priority, name);
    }
    *priority_streak = 0;
    return queue_dequeue(general, name);
}

int main(void) {
    t_queue priority, general, served;
    char command[10], name[NAME_SIZE];
    int priority_streak = 0;

    queue_init(&priority);
    queue_init(&general);
    queue_init(&served);

    while (scanf("%9s", command) == 1 && command[0] != 'f') {
        if (command[0] == 'p' || command[0] == 'g') {
            scanf("%49s", name);
            queue_enqueue(command[0] == 'p' ? &priority : &general, name);
        } else if (command[0] == 's' && call_next(&priority, &general, &priority_streak, name)) {
            queue_enqueue(&served, name);
        }
    }

    while (queue_dequeue(&served, name))
        printf("%s\n", name);
    return 0;
}
