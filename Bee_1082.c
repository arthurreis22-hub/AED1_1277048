
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1082>>
Data        : 05/12/2026
Objetivo    : Encontrar e imprimir os componentes conexos de um grafo
Dificuldade : <<<entender como identificar os grupos de vertices conectados>>>
Uso de IA   : <<<explicar melhor como funciona a busca em profundidade para encontrar os componentes>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int matriz[26][26];
int visitado[26];
int componente[26];
int quantidade;

void DFS(int vertice, int n) {
    visitado[vertice] = 1;

    componente[quantidade] = vertice;
    quantidade++;

    for (int i = 0; i < n; i++) {
        if (matriz[vertice][i] == 1 && visitado[i] == 0) {
            DFS(i, n);
        }
    }
}

void ordenar(int n) {
    int aux;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (componente[i] > componente[j]) {
                aux = componente[i];
                componente[i] = componente[j];
                componente[j] = aux;
            }
        }
    }
}

int main() {
    int t, n, m;
    char a, b;
    int total;

    scanf("%d", &t);

    for (int caso = 1; caso <= t; caso++) {

        scanf("%d %d", &n, &m);

        for (int i = 0; i < n; i++) {
            visitado[i] = 0;

            for (int j = 0; j < n; j++) {
                matriz[i][j] = 0;
            }
        }

        for (int i = 0; i < m; i++) {
            scanf(" %c %c", &a, &b);

            matriz[a - 'a'][b - 'a'] = 1;
            matriz[b - 'a'][a - 'a'] = 1;
        }

        printf("Case #%d:\n", caso);

        total = 0;

        for (int i = 0; i < n; i++) {

            if (visitado[i] == 0) {
                quantidade = 0;

                DFS(i, n);

                ordenar(quantidade);

                for (int j = 0; j < quantidade; j++) {
                    printf("%c,", componente[j] + 'a');
                }

                printf("\n");

                total++;
            }
        }

        printf("%d connected components\n\n", total);
    }

    return 0;
}

