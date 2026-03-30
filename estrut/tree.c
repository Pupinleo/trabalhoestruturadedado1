#include <stdio.h>
#include <stdlib.h>
#include "tree.h"

BTree* createBTree(int t) {
    BTree* tree = malloc(sizeof(BTree));
    tree->t = t;
    tree->root = NULL;
    return tree;
}

void splitChild(Node *x, int i, Node *y) {
    int t = y->t;

    Node *z = createNode(t, y->leaf);
    z->n = t - 1;

    for (int j = 0; j < t - 1; j++)
        z->keys[j] = y->keys[j + t];

    if (!y->leaf) {
        for (int j = 0; j < t; j++)
            z->C[j] = y->C[j + t];
    }

    y->n = t - 1;

    for (int j = x->n; j >= i + 1; j--)
        x->C[j + 1] = x->C[j];

    x->C[i + 1] = z;

    for (int j = x->n - 1; j >= i; j--)
        x->keys[j + 1] = x->keys[j];

    x->keys[i] = y->keys[t - 1];
    x->n++;
}

void insertNonFull(Node *x, Aluno k) {
    int i = x->n - 1;

    if (x->leaf) {
        while (i >= 0 && k.matricula < x->keys[i].matricula) {
            x->keys[i + 1] = x->keys[i];
            i--;
        }
        x->keys[i + 1] = k;
        x->n++;
    } else {
        while (i >= 0 && k.matricula < x->keys[i].matricula) i--;
        i++;

        if (x->C[i]->n == 2 * x->t - 1) {
            splitChild(x, i, x->C[i]);
            if (k.matricula > x->keys[i].matricula) i++;
        }

        insertNonFull(x->C[i], k);
    }
}

void insert(BTree *tree, Aluno k) {
    if (tree->root == NULL) {
        tree->root = createNode(tree->t, true);
        tree->root->keys[0] = k;
        tree->root->n = 1;
        return;
    }

    if (tree->root->n == 2 * tree->t - 1) {
        Node *s = createNode(tree->t, false);
        s->C[0] = tree->root;

        splitChild(s, 0, tree->root);

        int i = 0;
        if (k.matricula > s->keys[0].matricula) i++;

        insertNonFull(s->C[i], k);
        tree->root = s;
    } else {
        insertNonFull(tree->root, k);
    }
}

Aluno* search(BTree *tree, int matricula) {
    Node *x = tree->root;

    while (x != NULL) {
        int i = 0;
        while (i < x->n && matricula > x->keys[i].matricula) i++;

        if (i < x->n && matricula == x->keys[i].matricula)
            return &x->keys[i];

        if (x->leaf) return NULL;
        x = x->C[i];
    }
    return NULL;
}

void listarCompleto(Node *node, const char *arquivoDados) {
    if (!node) return;

    for (int i = 0; i < node->n; i++) {
        if (!node->leaf)
            listarCompleto(node->C[i], arquivoDados);

        FILE *fp = fopen(arquivoDados, "rb");
        if (fp) {
            RegistroAluno reg;
            fseek(fp, node->keys[i].posicao, SEEK_SET);
            fread(&reg, sizeof(RegistroAluno), 1, fp);

            printf("Matricula: %d | Nome: %s | Tel: %s\n",
                   reg.matricula, reg.nome, reg.telefone);

            fclose(fp);
        }
    }

    if (!node->leaf)
        listarCompleto(node->C[node->n], arquivoDados);
}

void freeNode(Node *node) {
    if (!node) return;

    if (!node->leaf) {
        for (int i = 0; i <= node->n; i++)
            freeNode(node->C[i]);
    }

    free(node->keys);
    free(node->C);
    free(node);
}

void freeBTree(BTree *tree) {
    if (!tree) return;
    freeNode(tree->root);
    free(tree);
}

void carregarArquivoNaArvore(BTree *tree, FILE *arquivoDados) {
    RegistroAluno reg;
    long pos;

    rewind(arquivoDados);

    while (1) {
        pos = ftell(arquivoDados);

        if (fread(&reg, sizeof(RegistroAluno), 1, arquivoDados) != 1)
            break;

        Aluno idx;
        idx.matricula = reg.matricula;
        idx.posicao = pos;

        insert(tree, idx);
    }
}

void salvarIndiceRec(Node *node, FILE *fp) {
    if (!node) return;

    for (int i = 0; i < node->n; i++) {
        if (!node->leaf)
            salvarIndiceRec(node->C[i], fp);

        fwrite(&node->keys[i], sizeof(Aluno), 1, fp);
    }

    if (!node->leaf)
        salvarIndiceRec(node->C[node->n], fp);
}

void salvarIndice(BTree *tree, const char *nomeArquivo) {
    FILE *fp = fopen(nomeArquivo, "wb");
    if (!fp) return;

    salvarIndiceRec(tree->root, fp);
    fclose(fp);
}
void gravarNosRec(Node *node, FILE *fp) {
    if (!node) return;

    fprintf(fp, "No %p | leaf=%d | n=%d | chaves: ",
            node, node->leaf, node->n);

    for (int i = 0; i < node->n; i++) {
        fprintf(fp, "%d ", node->keys[i].matricula);
    }

    fprintf(fp, "\n");

    if (!node->leaf) {
        for (int i = 0; i <= node->n; i++) {
            gravarNosRec(node->C[i], fp);
        }
    }
}

void gravarArvore(BTree *tree, const char *nomeArquivo) {
    FILE *fp = fopen(nomeArquivo, "w");
    if (!fp) return;

    fprintf(fp, "Raiz: %p\n", tree->root);

    gravarNosRec(tree->root, fp);

    fclose(fp);
}