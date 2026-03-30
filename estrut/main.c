#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"

#define ARQUIVO_DADOS "alunos.dat"
#define ARQUIVO_INDICE "indice.dat"

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    BTree *arvore = createBTree(3);

    FILE *arquivoDados = fopen(ARQUIVO_DADOS, "ab+");
    if (!arquivoDados) {
        printf("Erro ao abrir arquivo\n");
        return 1;
    }

    carregarArquivoNaArvore(arvore, arquivoDados);

    int op;

    do {
        printf("\n1-Cadastrar\n2-Pesquisar\n3-Gravar\n0-Sair\nOpcao: ");
        scanf("%d", &op);

        switch (op) {

            case 1: {
                RegistroAluno reg;
                Aluno idx;

                printf("Matricula: ");
                scanf("%d", &reg.matricula);
                limparBuffer();

                if (search(arvore, reg.matricula)) {
                    printf("Ja existe!\n");
                    break;
                }

                printf("Nome: ");
                fgets(reg.nome, 100, stdin);
                reg.nome[strcspn(reg.nome, "\n")] = 0;

                printf("Telefone: ");
                fgets(reg.telefone, 20, stdin);
                reg.telefone[strcspn(reg.telefone, "\n")] = 0;

                fseek(arquivoDados, 0, SEEK_END);
                long pos = ftell(arquivoDados);

                fwrite(&reg, sizeof(reg), 1, arquivoDados);
                fflush(arquivoDados);

                idx.matricula = reg.matricula;
                idx.posicao = pos;

                insert(arvore, idx);

                printf("Salvo!\n");
                break;
            }

            case 2: {
                int m;
                printf("Matricula: ");
                scanf("%d", &m);

                Aluno *a = search(arvore, m);

                if (a) {
                    RegistroAluno reg;

                    fseek(arquivoDados, a->posicao, SEEK_SET);
                    fread(&reg, sizeof(reg), 1, arquivoDados);

                    printf("Nome: %s\nTel: %s\n", reg.nome, reg.telefone);
                } else {
                    printf("Nao encontrado\n");
                }
                break;
            }

            case 3:
            gravarArvore(arvore, ARQUIVO_INDICE);
            printf("Arvore gravada!\n");
            break;

            case 0:
                salvarIndice(arvore, ARQUIVO_INDICE);
                fclose(arquivoDados);
                freeBTree(arvore);
                printf("Fim\n");
                break;
        }

    } while (op != 0);

    return 0;
}