#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "binary_tree.h"

static void free_nodes(t_node *node) {
    if (node == NULL) return;
    free_nodes(node->left);
    free_nodes(node->right);
    free(node);
}

static int parse_node(const char **s, t_node **out) {
    *out = NULL;
    if (**s != '(') return 0;
    (*s)++;
    if (**s == ')') {
        (*s)++;
        return 1;
    }
    t_node *node = calloc(1, sizeof(t_node));
    *out = node;
    int len = 0;
    while (**s && **s != ',' && **s != '(' && **s != ')' && len < LABEL_SIZE - 1)
        node->label[len++] = *(*s)++;
    if (len == 0 || **s != ',') return 0;
    (*s)++;
    if (!parse_node(s, &node->left) || **s != ',') return 0;
    (*s)++;
    if (!parse_node(s, &node->right) || **s != ')') return 0;
    (*s)++;
    return 1;
}

static void remove_spaces(const char *src, char *dst) {
    for (; *src; src++)
        if (*src != ' ' && *src != '\t' && *src != '\n' && *src != '\r')
            *dst++ = *src;
    *dst = '\0';
}

t_binary_tree *tree_create(const char *expression) {
    char *clean = malloc(strlen(expression) + 1);
    remove_spaces(expression, clean);
    const char *s = clean;
    t_node *root;
    int ok = parse_node(&s, &root) && *s == '\0';
    free(clean);
    if (!ok) {
        free_nodes(root);
        return NULL;
    }
    t_binary_tree *tree = malloc(sizeof(t_binary_tree));
    tree->root = root;
    return tree;
}

void tree_destroy(t_binary_tree *tree) {
    if (tree == NULL) return;
    free_nodes(tree->root);
    free(tree);
}

static void pre_order(t_node *node) {
    if (node == NULL) return;
    printf("%s ", node->label);
    pre_order(node->left);
    pre_order(node->right);
}

static void in_order(t_node *node) {
    if (node == NULL) return;
    in_order(node->left);
    printf("%s ", node->label);
    in_order(node->right);
}

static void post_order(t_node *node) {
    if (node == NULL) return;
    post_order(node->left);
    post_order(node->right);
    printf("%s ", node->label);
}

void tree_pre_order(t_binary_tree *tree) {
    pre_order(tree->root);
    printf("\n");
}

void tree_in_order(t_binary_tree *tree) {
    in_order(tree->root);
    printf("\n");
}

void tree_post_order(t_binary_tree *tree) {
    post_order(tree->root);
    printf("\n");
}

static int height(t_node *node) {
    if (node == NULL) return -1;
    int left = height(node->left);
    int right = height(node->right);
    return 1 + (left > right ? left : right);
}

static t_node *find(t_node *node, const char *label) {
    if (node == NULL || strcmp(node->label, label) == 0) return node;
    t_node *found = find(node->left, label);
    return found ? found : find(node->right, label);
}

int tree_node_height(t_binary_tree *tree, const char *label) {
    t_node *node = find(tree->root, label);
    return node ? height(node) : -1;
}

static void print_node(t_node *node, int level) {
    if (node == NULL) return;
    print_node(node->right, level + 1);
    printf("%*s%s\n", level * 3, "", node->label);
    print_node(node->left, level + 1);
}

void tree_print(t_binary_tree *tree) {
    print_node(tree->root, 0);
}
