
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1069>>
Data        : 05/12/2026
Objetivo    : Contar a quantidade de diamantes completos usando uma pilha
Dificuldade : <<<conseguir entender quando empilhar e desempilhar os caracteres>>>
Uso de IA   : <<<explicar melhor como usar a pilha para identificar cada diamante completo>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char caractere;
    struct No *prox;
} No;

void empilhar(No **topo, char caractere) {
    No *novo;

    novo = malloc(sizeof(No));

    novo->caractere = caractere;
    novo->prox = *topo;

    *topo = novo;
}

void desempilhar(No **topo) {
    No *aux;

    if (*topo != NULL) {
        aux = *topo;
        *topo = (*topo)->prox;
        free(aux);
    }
}

void liberarPilha(No **topo) {
    No *aux;

    while (*topo != NULL) {
        aux = *topo;
        *topo = (*topo)->prox;
        free(aux);
    }
}

int main() {
    int n;
    int i, j;
    int diamantes;
    char entrada[1001];
    No *topo;

    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        scanf("%s", entrada);

        topo = NULL;
        diamantes = 0;

        for (j = 0; j < strlen(entrada); j++) {
            if (entrada[j] == '<') {
                empilhar(&topo, '<');
            }
            else if (entrada[j] == '>' && topo != NULL) {
                desempilhar(&topo);
                diamantes++;
            }
        }

        printf("%d\n", diamantes);

        liberarPilha(&topo);
    }

    return 0;
}

