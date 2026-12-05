
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1191>>
Data        : 05/12/2026
Objetivo    : Reconstruir uma arvore binaria e imprimir seu percurso posfixo
Dificuldade : <<<conseguir separar os elementos da arvore em cada chamada recursiva>>>
Uso de IA   : <<<explicar melhor como usar a pre ordem e a infixa para encontrar os filhos de cada raiz>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

void posOrdem(char prefixa[], char infixa[], int inicio, int fim,
              int *indice) {
    int i;
    char raiz;

    if (inicio > fim) {
        return;
    }

    raiz = prefixa[*indice];
    (*indice)++;

    for (i = inicio; i <= fim; i++) {
        if (infixa[i] == raiz) {
            break;
        }
    }

    posOrdem(prefixa, infixa, inicio, i - 1, indice);
    posOrdem(prefixa, infixa, i + 1, fim, indice);

    printf("%c", raiz);
}

int main() {
    char prefixa[30];
    char infixa[30];
    int tamanho;
    int indice;

    while (scanf("%s %s", prefixa, infixa) != EOF) {
        tamanho = strlen(prefixa);
        indice = 0;

        posOrdem(prefixa, infixa, 0, tamanho - 1, &indice);

        printf("\n");
    }

    return 0;
}

