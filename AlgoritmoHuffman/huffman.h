#ifndef HUFFMAN_H
#define HUFFMAN_H

#define SYMBOLS 256

typedef struct t_huffman_node {
    unsigned char symbol;
    int frequency;
    struct t_huffman_node *left;
    struct t_huffman_node *right;
} t_huffman_node;

typedef struct {
    int frequency[SYMBOLS];
    char *code[SYMBOLS];
    t_huffman_node *root;
} t_huffman;

void huffman_init(t_huffman *huffman);
void huffman_add(t_huffman *huffman, unsigned char symbol, int frequency);
int huffman_calc(t_huffman *huffman);
void huffman_print(t_huffman *huffman);
int huffman_encode(t_huffman *huffman, const char *text);
int huffman_decode(t_huffman *huffman, const char *bits);
void huffman_clear(t_huffman *huffman);

#endif