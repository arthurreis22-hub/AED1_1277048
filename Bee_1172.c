
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1172>>
Data        : 05/12/2026
Objetivo    : Substituir os valores menores ou iguais a zero por 1 usando ponteiros
Dificuldade : <<<conseguir percorrer e alterar os valores do vetor usando apenas ponteiros>>>
Uso de IA   : <<<explicar melhor como acessar as posicoes do vetor utilizando aritmetica de ponteiros>>>
-------------------------------------------------------------------------- */

#include <stdio.h>

int main() {
    int x[10];
    int *p;
    int i;

    p = x;

    for (i = 0; i < 10; i++) {
        scanf("%d", p + i);

        if (*(p + i) <= 0) {
            *(p + i) = 1;
        }
    }

    for (i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, *(p + i));
    }

    return 0;
}

