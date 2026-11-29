#include <stdio.h>
#include <string.h>
#include "huffman.h"

int main(void) {
    t_huffman huffman;
    char command[16], text[4096];
    int frequency;

    huffman_init(&huffman);
    while (printf("->"), scanf("%15s", command) == 1) {
        if (strcmp(command, "exit") == 0) break;
        if (strcmp(command, "add") == 0) {
            if (scanf(" %c %d", &text[0], &frequency) == 2)
                huffman_add(&huffman, text[0], frequency);
        } else if (strcmp(command, "calc") == 0) {
            huffman_calc(&huffman);
        } else if (strcmp(command, "print") == 0) {
            huffman_print(&huffman);
        } else if (strcmp(command, "cod") == 0) {
            scanf("%4095s", text);
            if (!huffman_encode(&huffman, text)) printf("invalido\n");
        } else if (strcmp(command, "dec") == 0) {
            scanf("%4095s", text);
            if (!huffman_decode(&huffman, text)) printf("invalido\n");
        } else if (strcmp(command, "clear") == 0) {
            huffman_clear(&huffman);
        }
    }

    huffman_clear(&huffman);
    return 0;
}