
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1201>>
Data        : 05/12/2026
Objetivo    : Realizar operacoes de insercao, busca e remocao em uma ABP
Dificuldade : <<<conseguir entender como remover um no sem desorganizar a arvore>>>
Uso de IA   : <<<explicar melhor como substituir um no removido quando ele possui dois filhos>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No *inserir(No *raiz, int valor) {
    if (raiz == NULL) {
        raiz = malloc(sizeof(No));
        raiz->valor = valor;
        raiz->esq = NULL;
        raiz->dir = NULL;
    }
    else if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    }
    else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }

    return raiz;
}

int buscar(No *raiz, int valor) {
    if (raiz == NULL) {
        return 0;
    }

    if (raiz->valor == valor) {
        return 1;
    }

    if (valor < raiz->valor) {
        return buscar(raiz->esq, valor);
    }

    return buscar(raiz->dir, valor);
}

void remover(No **raiz, int valor) {
    No *atual;
    No **maior;
    No *aux;

    if (*raiz == NULL) {
        return;
    }

    atual = *raiz;

    if (valor < atual->valor) {
        remover(&atual->esq, valor);
    }
    else if (valor > atual->valor) {
        remover(&atual->dir, valor);
    }
    else {
        if (atual->esq == NULL) {
            *raiz = atual->dir;
            free(atual);
        }
        else if (atual->dir == NULL) {
            *raiz = atual->esq;
            free(atual);
        }
        else {
            maior = &atual->esq;

            while ((*maior)->dir != NULL) {
                maior = &(*maior)->dir;
            }

            aux = *maior;
            atual->valor = aux->valor;
            *maior = aux->esq;

            free(aux);
        }
    }
}

void imprimirPrefixa(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        if (*primeiro == 0) {
            printf(" ");
        }

        printf("%d", raiz->valor);
        *primeiro = 0;

        imprimirPrefixa(raiz->esq, primeiro);
        imprimirPrefixa(raiz->dir, primeiro);
    }
}

void imprimirInfixa(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        imprimirInfixa(raiz->esq, primeiro);

        if (*primeiro == 0) {
            printf(" ");
        }

        printf("%d", raiz->valor);
        *primeiro = 0;

        imprimirInfixa(raiz->dir, primeiro);
    }
}

void imprimirPosfixa(No *raiz, int *primeiro) {
    if (raiz != NULL) {
        imprimirPosfixa(raiz->esq, primeiro);
        imprimirPosfixa(raiz->dir, primeiro);

        if (*primeiro == 0) {
            printf(" ");
        }

        printf("%d", raiz->valor);
        *primeiro = 0;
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
    No *raiz;
    int valor;
    int primeiro;
    char comando[20];

    raiz = NULL;

    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "I") == 0) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }
        else if (strcmp(comando, "P") == 0) {
            scanf("%d", &valor);

            if (buscar(raiz, valor) == 1) {
                printf("%d existe\n", valor);
            }
            else {
                printf("%d nao existe\n", valor);
            }
        }
        else if (strcmp(comando, "R") == 0) {
            scanf("%d", &valor);
            remover(&raiz, valor);
        }
        else if (strcmp(comando, "PREFIXA") == 0) {
            primeiro = 1;
            imprimirPrefixa(raiz, &primeiro);
            printf("\n");
        }
        else if (strcmp(comando, "INFIXA") == 0) {
            primeiro = 1;
            imprimirInfixa(raiz, &primeiro);
            printf("\n");
        }
        else if (strcmp(comando, "POSFIXA") == 0) {
            primeiro = 1;
            imprimirPosfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    liberarArvore(raiz);

    return 0;
}

