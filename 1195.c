/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1195>>
Data        : 19/11/2026
Objetivo    : Fazer uma arvore binaria de busca e imprimir em pre ordem, ordem e pos ordem
Dificuldade : <<<entender oq sao essas ordens>>>
Uso de IA   : <<<explicar como cada ordem funciona>>>
-------------------------------------------------------------------------- */


#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No* criarNo(int valor) {
    No *novo = malloc(sizeof(No));

    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

No* inserir(No *raiz, int valor) {
    if (raiz == NULL)
        return criarNo(valor);

    if (valor < raiz->valor)
        raiz->esq = inserir(raiz->esq, valor);
    else
        raiz->dir = inserir(raiz->dir, valor);

    return raiz;
}

void preOrdem(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        if ((*primeiro) != 1)
            printf(" ");

        printf("%d", raiz->valor);
        *primeiro = 0;

        preOrdem(raiz->esq, primeiro);
        preOrdem(raiz->dir, primeiro);
    }
}

void emOrdem(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        emOrdem(raiz->esq, primeiro);

        if ((*primeiro) != 1)
            printf(" ");

        printf("%d", raiz->valor);
        *primeiro = 0;

        emOrdem(raiz->dir, primeiro);
    }
}

void posOrdem(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        posOrdem(raiz->esq, primeiro);
        posOrdem(raiz->dir, primeiro);

        if ((*primeiro) != 1)
            printf(" ");

        printf("%d", raiz->valor);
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
    int c, n, valor, i;
    No *raiz;

    scanf("%d", &c);

    for (i = 1; i <= c; i++) {
        raiz = NULL;

        scanf("%d", &n);

        while (n--) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }

        printf("Case %d:\n", i);

        printf("Pre.: ");
        int primeiro = 1;
        preOrdem(raiz, &primeiro);
        printf("\n");

        printf("In..: ");
        primeiro = 1;
        emOrdem(raiz, &primeiro);
        printf("\n");

        printf("Post: ");
        primeiro = 1;
        posOrdem(raiz, &primeiro);
        printf("\n\n");

        liberar(raiz);
    }

    return 0;
}

