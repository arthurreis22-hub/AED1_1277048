/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1194>>
Data        : 05/12/2026
Objetivo    : Reconstruir uma arvore binaria e imprimir em pos ordem
Dificuldade : <<<conseguir entender como montar a arvore a partir dos percursos>>>
Uso de IA   : <<<explicar melhor como achar a raiz e montar cada parte da arvore>>>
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

No* montarArvore(char prefixa[], char infixa[], int inicio, int fim, int *pos) {
    if (inicio > fim)
        return NULL;

    char raiz = prefixa[*pos];
    (*pos)++;

    No *novo = criarNo(raiz);

    int i;

    for (i = inicio; i <= fim; i++) {
        if (infixa[i] == raiz)
            break;
    }

    novo->esq = montarArvore(prefixa, infixa, inicio, i - 1, pos);
    novo->dir = montarArvore(prefixa, infixa, i + 1, fim, pos);

    return novo;
}

void posOrdem(No *raiz) {
    if (raiz != NULL) {
        posOrdem(raiz->esq);
        posOrdem(raiz->dir);
        printf("%c", raiz->valor);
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
    int c, n, pos;
    char prefixa[305], infixa[305];
    No *raiz;

    scanf("%d", &c);

    while (c--) {
        scanf("%d %s %s", &n, prefixa, infixa);

        pos = 0;

        raiz = montarArvore(prefixa, infixa, 0, n - 1, &pos);

        posOrdem(raiz);
        printf("\n");

        liberar(raiz);
    }

    return 0;
}

