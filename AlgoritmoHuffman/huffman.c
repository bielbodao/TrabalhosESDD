#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

static t_huffman_node *new_node(unsigned char symbol, int frequency, t_huffman_node *left, t_huffman_node *right) {
    t_huffman_node *node = malloc(sizeof(t_huffman_node));
    node->symbol = symbol;
    node->frequency = frequency;
    node->left = left;
    node->right = right;
    return node;
}

static void free_tree(t_huffman_node *node) {
    if (node == NULL) return;
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

static void free_codes(t_huffman *huffman) {
    free_tree(huffman->root);
    huffman->root = NULL;
    for (int i = 0; i < SYMBOLS; i++) {
        free(huffman->code[i]);
        huffman->code[i] = NULL;
    }
}

void huffman_init(t_huffman *huffman) {
    memset(huffman, 0, sizeof(t_huffman));
}

void huffman_add(t_huffman *huffman, unsigned char symbol, int frequency) {
    huffman->frequency[symbol] = frequency;
}

static int comes_before(t_huffman_node *a, t_huffman_node *b) {
    if (a->frequency != b->frequency) return a->frequency < b->frequency;
    return a->symbol < b->symbol;
}

static t_huffman_node *extract_min(t_huffman_node **nodes, int *count) {
    int min = 0;
    for (int i = 1; i < *count; i++)
        if (comes_before(nodes[i], nodes[min])) min = i;
    t_huffman_node *node = nodes[min];
    nodes[min] = nodes[--(*count)];
    return node;
}

static void build_codes(t_huffman *huffman, t_huffman_node *node, char *path, int depth) {
    if (node->left == NULL) {
        if (depth == 0) path[depth++] = '0';
        path[depth] = '\0';
        huffman->code[node->symbol] = strdup(path);
        return;
    }
    path[depth] = '0';
    build_codes(huffman, node->left, path, depth + 1);
    path[depth] = '1';
    build_codes(huffman, node->right, path, depth + 1);
}

int huffman_calc(t_huffman *huffman) {
    t_huffman_node *nodes[SYMBOLS];
    int count = 0;
    free_codes(huffman);
    for (int i = 0; i < SYMBOLS; i++)
        if (huffman->frequency[i] > 0)
            nodes[count++] = new_node(i, huffman->frequency[i], NULL, NULL);
    if (count == 0) return 0;
    while (count > 1) {
        t_huffman_node *left = extract_min(nodes, &count);
        t_huffman_node *right = extract_min(nodes, &count);
        unsigned char symbol = left->symbol < right->symbol ? left->symbol : right->symbol;
        nodes[count++] = new_node(symbol, left->frequency + right->frequency, left, right);
    }
    huffman->root = nodes[0];
    char path[SYMBOLS + 1];
    build_codes(huffman, huffman->root, path, 0);
    return 1;
}

void huffman_print(t_huffman *huffman) {
    for (int i = 0; i < SYMBOLS; i++)
        if (huffman->code[i])
            printf("%c com frequencia %d codificado como %s\n", i, huffman->frequency[i], huffman->code[i]);
}

static int minimum_bits(t_huffman *huffman) {
    int symbols = 0, bits = 1;
    for (int i = 0; i < SYMBOLS; i++)
        if (huffman->code[i]) symbols++;
    while ((1 << bits) < symbols) bits++;
    return bits;
}

int huffman_encode(t_huffman *huffman, const char *text) {
    int total = 0, length = strlen(text);
    for (int i = 0; i < length; i++)
        if (huffman->code[(unsigned char)text[i]] == NULL) return 0;
    for (int i = 0; i < length; i++) {
        char *code = huffman->code[(unsigned char)text[i]];
        printf("%s", code);
        total += strlen(code);
    }
    printf(" %.2f%% %.2f%%\n", 100.0 * total / (length * 8), 100.0 * total / (length * minimum_bits(huffman)));
    return 1;
}

int huffman_decode(t_huffman *huffman, const char *bits) {
    t_huffman_node *root = huffman->root;
    if (root == NULL) return 0;
    char *text = malloc(strlen(bits) + 1);
    int length = 0;
    t_huffman_node *node = root;
    for (const char *b = bits; *b; b++) {
        if (*b != '0' && *b != '1') break;
        if (root->left) node = *b == '0' ? node->left : node->right;
        if (node->left == NULL) {
            text[length++] = node->symbol;
            node = root;
        }
    }
    text[length] = '\0';
    int ok = node == root && strspn(bits, "01") == strlen(bits);
    if (ok) printf("%s\n", text);
    free(text);
    return ok;
}

void huffman_clear(t_huffman *huffman) {
    free_codes(huffman);
    memset(huffman->frequency, 0, sizeof(huffman->frequency));
}