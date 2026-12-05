/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 05/12/2026
Objetivo    : Ordenar os marmores e encontrar a primeira posicao de cada numero procurado.
Dificuldade : <<<entender como fazer a busca binaria encontrar a primeira ocorrencia>>>
Uso de IA   : <<<explicar melhor como funciona a busca binaria quando existem numeros repetidos>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int comparar(const void *a, const void *b) {
    int x, y;

    x = *(int *)a;
    y = *(int *)b;

    return x - y;
}

int buscaBinaria(int vetor[], int tamanho, int valor) {
    int inicio, fim, meio, resposta;

    inicio = 0;
    fim = tamanho - 1;
    resposta = -1;

    while (inicio <= fim) {
        meio = (inicio + fim) / 2;

        if (vetor[meio] == valor) {
            resposta = meio;
            fim = meio - 1;
        } else if (vetor[meio] < valor) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }

    return resposta;
}

int main() {
    int n, q, caso;
    int i, numero, posicao;
    int marmores[10000];

    caso = 1;

    while (scanf("%d %d", &n, &q) == 2) {
        if (n == 0 && q == 0) {
            break;
        }

        for (i = 0; i < n; i++) {
            scanf("%d", &marmores[i]);
        }

        qsort(marmores, n, sizeof(int), comparar);

        printf("CASE# %d:\n", caso);

        for (i = 0; i < q; i++) {
            scanf("%d", &numero);

            posicao = buscaBinaria(marmores, n, numero);

            if (posicao == -1) {
                printf("%d not found\n", numero);
            } else {
                printf("%d found at %d\n", numero, posicao + 1);
            }
        }

        caso++;
    }

    return 0;
}
