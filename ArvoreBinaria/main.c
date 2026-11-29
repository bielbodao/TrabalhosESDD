#include <stdio.h>
#include <string.h>
#include "binary_tree.h"

int main(void) {
    char line[1024], command[16], arg[1000];
    t_binary_tree *tree = NULL;

    while (fgets(line, sizeof(line), stdin)) {
        arg[0] = '\0';
        if (sscanf(line, "%15s %999[^\n]", command, arg) < 1) continue;

        if (strcmp(command, "exit") == 0) break;

        if (strcmp(command, "create") == 0) {
            tree_destroy(tree);
            tree = tree_create(arg);
            if (tree == NULL) printf("invalid\n");
        } else if (tree == NULL) {
            printf("invalid\n");
        } else if (strcmp(command, "pre") == 0) {
            tree_pre_order(tree);
        } else if (strcmp(command, "in") == 0) {
            tree_in_order(tree);
        } else if (strcmp(command, "post") == 0) {
            tree_post_order(tree);
        } else if (strcmp(command, "height") == 0) {
            int h = tree_node_height(tree, arg);
            if (h < 0) printf("invalid\n");
            else printf("%d\n", h);
        } else if (strcmp(command, "print") == 0) {
            tree_print(tree);
        }
    }

    tree_destroy(tree);
    return 0;
}
