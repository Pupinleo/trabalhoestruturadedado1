#ifndef TREE_H
#define TREE_H

#include "node.h"

typedef struct BTree {
    Node *root;
    int t;
} BTree;

BTree* createBTree(int t);
void insert(BTree *tree, Aluno k);
Aluno* search(BTree *tree, int matricula);

void listarCompleto(Node *node, const char *arquivoDados);
void carregarArquivoNaArvore(BTree *tree, FILE *arquivoDados);
void salvarIndice(BTree *tree, const char *nomeArquivo);

void freeNode(Node *node);
void freeBTree(BTree *tree);

void gravarArvore(BTree *tree, const char *nomeArquivo);

#endif