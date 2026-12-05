/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1610>>
Data        : 18/11/2026
Objetivo    : Verificar se tem ciclos na dependencia dos documentos
Dificuldade : <<<Usar DFS em um grafo direcionado para identificar esses ciclos>>>
Uso de IA   : <<<Como saber q a dependencia de um documento ja voltou e ja tinha sido visitada>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int destino;
    struct No *prox;
} No;

void inserirAresta(No **lista, int origem, int destino, int *grau) {
    No *novo;

    novo = malloc(sizeof(No));

    novo->destino = destino;
    novo->prox = lista[origem];

    lista[origem] = novo;

    grau[destino]++;
}

int verificarCiclo(No **lista, int grau[], int n) {
    int *fila;
    int inicio, fim;
    int atual, processados;
    int i;
    No *aux;

    fila = malloc(n * sizeof(int));

    inicio = 0;
    fim = 0;
    processados = 0;

    for (i = 1; i <= n; i++) {
        if (grau[i] == 0) {
            fila[fim] = i;
            fim++;
        }
    }

    while (inicio < fim) {
        atual = fila[inicio];
        inicio++;

        processados++;

        aux = lista[atual];

        while (aux != NULL) {
            grau[aux->destino]--;

            if (grau[aux->destino] == 0) {
                fila[fim] = aux->destino;
                fim++;
            }

            aux = aux->prox;
        }
    }

    free(fila);

    if (processados == n)
        return 0;

    return 1;
}

void liberarLista(No **lista, int n) {
    int i;
    No *atual;
    No *aux;

    for (i = 1; i <= n; i++) {
        atual = lista[i];

        while (atual != NULL) {
            aux = atual;
            atual = atual->prox;
            free(aux);
        }
    }

    free(lista);
}

int main() {
    int t, n, m;
    int i, origem, destino;
    int *grau;
    No **lista;

    scanf("%d", &t);

    for (i = 0; i < t; i++) {
        scanf("%d %d", &n, &m);

        lista = malloc((n + 1) * sizeof(No *));
        grau = malloc((n + 1) * sizeof(int));

        for (origem = 1; origem <= n; origem++) {
            lista[origem] = NULL;
            grau[origem] = 0;
        }

        for (origem = 0; origem < m; origem++) {
            scanf("%d %d", &origem, &destino);

            inserirAresta(lista, origem, destino, grau);
        }

        if (verificarCiclo(lista, grau, n) == 1)
            printf("SIM\n");
        else
            printf("NAO\n");

        liberarLista(lista, n);
        free(grau);
    }

    return 0;
}

