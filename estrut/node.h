#ifndef NODE_H
#define NODE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct RegistroAluno {
    int matricula;
    char nome[100];
    char telefone[20];
} RegistroAluno;

typedef struct Aluno {
    int matricula;
    long posicao;
} Aluno;

typedef struct Node {
    Aluno *keys;
    int t;
    struct Node **C;
    int n;
    bool leaf;
} Node;

Node* createNode(int t, bool leaf);

#endif