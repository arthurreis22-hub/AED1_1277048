/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 05/12/2026
Objetivo    : Contar quantos alunos continuam na mesma posição depois da fila ser ordenada.
Dificuldade : <<<entender como comparar a fila original com a fila ordenada>>>
Uso de IA   : <<<explicar melhor como ordenar as alturas e contar os alunos que não mudaram de posição>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int comparar(const void *a, const void *b) {
    int x, y;

    x = *(int *)a;
    y = *(int *)b;

    if (x < y) {
        return 1;
    }

    if (x > y) {
        return -1;
    }

    return 0;
}

int main() {
    int n, quantidade, i, j;
    int original[1000], ordenada[1000];
    int iguais;

    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        scanf("%d", &quantidade);

        for (j = 0; j < quantidade; j++) {
            scanf("%d", &original[j]);
            ordenada[j] = original[j];
        }

        qsort(ordenada, quantidade, sizeof(int), comparar);

        iguais = 0;

        for (j = 0; j < quantidade; j++) {
            if (original[j] == ordenada[j]) {
                iguais++;
            }
        }

        printf("%d\n", iguais);
    }

    return 0;
}
