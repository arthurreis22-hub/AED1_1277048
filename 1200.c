
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1200>>
Data        : 05/12/2026
Objetivo    : Inserir, buscar e imprimir elementos de uma arvore binaria de pesquisa
Dificuldade : <<<entender como funcionam as insercoes e buscas na arvore>>>
Uso de IA   : <<<explicar melhor como funcionam os percursos e a busca na arvore>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char valor;
    struct No *esq;
    struct No *dir;
} No;

No* criarNo(char valor) {
    No *novo = malloc(sizeof(No));

    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

No* inserir(No *raiz, char valor) {
    if (raiz == NULL)
        return criarNo(valor);

    if (valor < raiz->valor)
        raiz->esq = inserir(raiz->esq, valor);
    else
        raiz->dir = inserir(raiz->dir, valor);

    return raiz;
}

int buscar(No *raiz, char valor) {
    if (raiz == NULL)
        return 0;

    if (raiz->valor == valor)
        return 1;

    if (valor < raiz->valor)
        return buscar(raiz->esq, valor);

    return buscar(raiz->dir, valor);
}

void infixa(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        infixa(raiz->esq, primeiro);

        if ((*primeiro) != 1)
            printf(" ");

        printf("%c", raiz->valor);
        *primeiro = 0;

        infixa(raiz->dir, primeiro);
    }
}

void prefixa(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        if ((*primeiro) != 1)
            printf(" ");

        printf("%c", raiz->valor);
        *primeiro = 0;

        prefixa(raiz->esq, primeiro);
        prefixa(raiz->dir, primeiro);
    }
}

void posfixa(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        posfixa(raiz->esq, primeiro);
        posfixa(raiz->dir, primeiro);

        if ((*primeiro) != 1)
            printf(" ");

        printf("%c", raiz->valor);
        *primeiro = 0;
    }
}

void liberar(No *raiz) {
    if (raiz != NULL) {
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}

int main() {
    No *raiz = NULL;
    char comando[10];
    char valor;
    int primeiro;

    while (scanf("%s", comando) != EOF) {

        if (strcmp(comando, "I") == 0) {
            scanf(" %c", &valor);
            raiz = inserir(raiz, valor);
        }

        else if (strcmp(comando, "P") == 0) {
            scanf(" %c", &valor);

            if (buscar(raiz, valor) == 1)
                printf("%c existe\n", valor);
            else
                printf("%c nao existe\n", valor);
        }

        else if (strcmp(comando, "INFIXA") == 0) {
            primeiro = 1;
            infixa(raiz, &primeiro);
            printf("\n");
        }

        else if (strcmp(comando, "PREFIXA") == 0) {
            primeiro = 1;
            prefixa(raiz, &primeiro);
            printf("\n");
        }

        else if (strcmp(comando, "POSFIXA") == 0) {
            primeiro = 1;
            posfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    liberar(raiz);

    return 0;
}

