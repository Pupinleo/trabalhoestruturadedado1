#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "node.h"

Node* createNode(int t, bool leaf) {
    Node* node = (Node*)malloc(sizeof(Node));
    int i;

    if (!node) return NULL;

    node->t = t;
    node->leaf = leaf;
    node->n = 0;

    node->keys = (Aluno*)malloc((2 * t - 1) * sizeof(Aluno));
    node->C = (Node**)malloc((2 * t) * sizeof(Node*));

    for (i = 0; i < 2 * t; i++) {
        node->C[i] = NULL;
    }

    return node;
}