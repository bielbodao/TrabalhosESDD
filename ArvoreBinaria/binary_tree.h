#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#define LABEL_SIZE 32

typedef struct t_node {
    char label[LABEL_SIZE];
    struct t_node *left;
    struct t_node *right;
} t_node;

typedef struct {
    t_node *root;
} t_binary_tree;

t_binary_tree *tree_create(const char *expression);
void tree_destroy(t_binary_tree *tree);
void tree_pre_order(t_binary_tree *tree);
void tree_in_order(t_binary_tree *tree);
void tree_post_order(t_binary_tree *tree);
int tree_node_height(t_binary_tree *tree, const char *label);
void tree_print(t_binary_tree *tree);

#endif
