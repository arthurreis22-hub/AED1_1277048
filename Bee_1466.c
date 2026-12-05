
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1466>>
Data        : 05/12/2026
Objetivo    : Montar uma arvore binaria e imprimir seus elementos por nivel
Dificuldade : <<<entender como percorrer a arvore por nivel usando uma fila>>>
Uso de IA   : <<<explicar melhor como funciona o percurso por nivel e o uso da fila>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

typedef struct Elemento {
    No *arvore;
    struct Elemento *prox;
} Elemento;

typedef struct Fila {
    Elemento *inicio;
    Elemento *fim;
} Fila;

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

void inicializarFila(Fila *fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
}

void inserirFila(Fila *fila, No *arvore) {
    Elemento *novo = malloc(sizeof(Elemento));

    novo->arvore = arvore;
    novo->prox = NULL;

    if (fila->fim == NULL)
        fila->inicio = novo;
    else
        fila->fim->prox = novo;

    fila->fim = novo;
}

No* retirarFila(Fila *fila) {
    Elemento *removido;
    No *arvore;

    removido = fila->inicio;
    arvore = removido->arvore;

    fila->inicio = removido->prox;

    if (fila->inicio == NULL)
        fila->fim = NULL;

    free(removido);

    return arvore;
}

int filaVazia(Fila *fila) {
    return fila->inicio == NULL;
}

void percursoPorNivel(No *raiz) {
    Fila fila;
    No *atual;
    int primeiro = 1;

    inicializarFila(&fila);
    inserirFila(&fila, raiz);

    while (filaVazia(&fila) == 0) {
        atual = retirarFila(&fila);

        if (primeiro != 1)
            printf(" ");

        printf("%d", atual->valor);
        primeiro = 0;

        if (atual->esq != NULL)
            inserirFila(&fila, atual->esq);

        if (atual->dir != NULL)
            inserirFila(&fila, atual->dir);
    }
}

void liberarArvore(No *raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        free(raiz);
    }
}

int main() {
    int c, n, valor;
    int i, j;
    
    No *raiz;

    scanf("%d", &c);

    for (i = 1; i <= c; i++) {
        raiz = NULL;

        scanf("%d", &n);

        for (j = 0; j < n; j++) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }

        printf("Case %d:\n", i);

        percursoPorNivel(raiz);

        printf("\n\n");

        liberarArvore(raiz);
    }

    return 0;
}

