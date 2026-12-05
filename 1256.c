/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1256
Data        : 05/12/2026
Objetivo    : Distribuir os numeros nas posicoes da tabela hash.
Dificuldade : <<<entender como tratar os numeros que caem na mesma posicao>>>
Uso de IA   : <<<explicar melhor como funciona o encadeamento das listas na tabela hash>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *prox;
} No;

int main() {
    int n, m, c;
    int i, j, posicao, numero;
    No *inicio[100], *fim[100], *novo, *atual;

    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        scanf("%d %d", &m, &c);

        for (j = 0; j < m; j++) {
            inicio[j] = NULL;
            fim[j] = NULL;
        }

        for (j = 0; j < c; j++) {
            scanf("%d", &numero);

            posicao = numero % m;

            novo = (No *) malloc(sizeof(No));
            novo->valor = numero;
            novo->prox = NULL;

            if (inicio[posicao] == NULL) {
                inicio[posicao] = novo;
                fim[posicao] = novo;
            } else {
                fim[posicao]->prox = novo;
                fim[posicao] = novo;
            }
        }

        if (i > 0) {
            printf("\n");
        }

        for (j = 0; j < m; j++) {
            printf("%d -> ", j);

            atual = inicio[j];

            while (atual != NULL) {
                printf("%d -> ", atual->valor);
                atual = atual->prox;
            }

            printf("\\\n");
        }

        for (j = 0; j < m; j++) {
            atual = inicio[j];

            while (atual != NULL) {
                novo = atual;
                atual = atual->prox;
                free(novo);
            }
        }
    }

    return 0;
}
