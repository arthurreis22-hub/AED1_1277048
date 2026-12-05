
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1076>>
Data        : 05/12/2026
Objetivo    : Calcular a quantidade de movimentos para desenhar o labirinto
Dificuldade : <<<conseguir entender como contar os movimentos durante a busca em profundidade>>>
Uso de IA   : <<<explicar melhor como a DFS percorre as arestas e volta pelos caminhos>>>
-------------------------------------------------------------------------- */

#include <stdio.h>

void DFS(int vertice, int v, int matriz[100][100],
         int visitado[100], int *quantidade) {
    int i;

    visitado[vertice] = 1;

    for (i = 0; i < v; i++) {
        if (matriz[vertice][i] == 1 && visitado[i] == 0) {
            (*quantidade)++;
            DFS(i, v, matriz, visitado, quantidade);
        }
    }
}

int main() {
    int t, n, v, a;
    int i, j, k;
    int origem, destino;
    int matriz[100][100];
    int visitado[100];
    int quantidade;

    scanf("%d", &t);

    for (i = 0; i < t; i++) {
        scanf("%d", &n);
        scanf("%d %d", &v, &a);

        quantidade = 0;

        for (j = 0; j < v; j++) {
            visitado[j] = 0;

            for (k = 0; k < v; k++) {
                matriz[j][k] = 0;
            }
        }

        for (j = 0; j < a; j++) {
            scanf("%d %d", &origem, &destino);

            matriz[origem][destino] = 1;
            matriz[destino][origem] = 1;
        }

        DFS(n, v, matriz, visitado, &quantidade);

        printf("%d\n", quantidade * 2);
    }

    return 0;
}

