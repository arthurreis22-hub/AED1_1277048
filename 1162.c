
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1162>>
Data        : 05/12/2026
Objetivo    : Calcular a quantidade minima de trocas para ordenar os vagoes
Dificuldade : <<<entender como contar as trocas sem precisar comparar todos os pares>>>
Uso de IA   : <<<explicar melhor como o Merge Sort consegue contar as inversoes durante a ordenacao>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

long long merge(int vagoes[], int auxiliar[], int inicio, int meio, int fim) {
    int i, j, k;
    long long trocas;

    i = inicio;
    j = meio + 1;
    k = inicio;
    trocas = 0;

    while (i <= meio && j <= fim) {
        if (vagoes[i] <= vagoes[j]) {
            auxiliar[k] = vagoes[i];
            i++;
        }
        else {
            auxiliar[k] = vagoes[j];
            j++;

            trocas += meio - i + 1;
        }

        k++;
    }

    while (i <= meio) {
        auxiliar[k] = vagoes[i];
        i++;
        k++;
    }

    while (j <= fim) {
        auxiliar[k] = vagoes[j];
        j++;
        k++;
    }

    for (i = inicio; i <= fim; i++) {
        vagoes[i] = auxiliar[i];
    }

    return trocas;
}

long long mergeSort(int vagoes[], int auxiliar[], int inicio, int fim) {
    int meio;
    long long trocas;

    trocas = 0;

    if (inicio < fim) {
        meio = (inicio + fim) / 2;

        trocas += mergeSort(vagoes, auxiliar, inicio, meio);
        trocas += mergeSort(vagoes, auxiliar, meio + 1, fim);
        trocas += merge(vagoes, auxiliar, inicio, meio, fim);
    }

    return trocas;
}

int main() {
    int t, l;
    int i, j;
    int *vagoes;
    int *auxiliar;
    long long trocas;

    scanf("%d", &t);

    for (i = 0; i < t; i++) {
        scanf("%d", &l);

        vagoes = malloc(l * sizeof(int));
        auxiliar = malloc(l * sizeof(int));

        for (j = 0; j < l; j++) {
            scanf("%d", &vagoes[j]);
        }

        trocas = mergeSort(vagoes, auxiliar, 0, l - 1);

        printf("Optimal train swapping takes %lld swaps.\n", trocas);

        free(vagoes);
        free(auxiliar);
    }

    return 0;
}

