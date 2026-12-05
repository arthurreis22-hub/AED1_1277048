
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1123>>
Data        : 05/12/2026
Objetivo    : Encontrar o menor custo para chegar ao destino respeitando a rota
Dificuldade : <<<entender como adaptar o Dijkstra para respeitar a rota obrigatoria>>>
Uso de IA   : <<<explicar melhor quais caminhos podem ser utilizados quando uma cidade pertence a rota>>>
-------------------------------------------------------------------------- */

#include <stdio.h>

#define INF 1000000000

int dijkstra(int n, int destino, int inicio, int matriz[250][250]) {
    int distancia[250];
    int visitado[250];
    int i, j;
    int menor, atual;

    for (i = 0; i < n; i++) {
        distancia[i] = INF;
        visitado[i] = 0;
    }

    distancia[inicio] = 0;

    for (i = 0; i < n; i++) {
        menor = INF;
        atual = -1;

        for (j = 0; j < n; j++) {
            if (visitado[j] == 0 && distancia[j] < menor) {
                menor = distancia[j];
                atual = j;
            }
        }

        if (atual == -1) {
            break;
        }

        visitado[atual] = 1;

        for (j = 0; j < n; j++) {
            if (matriz[atual][j] != INF && visitado[j] == 0) {
                if (distancia[j] > distancia[atual] + matriz[atual][j]) {
                    distancia[j] = distancia[atual] + matriz[atual][j];
                }
            }
        }
    }

    return distancia[destino];
}

int main() {
    int n, m, c, k;
    int matriz[250][250];
    int i, j;
    int u, v, p;

    while (scanf("%d %d %d %d", &n, &m, &c, &k) == 4) {
        if (n == 0 && m == 0 && c == 0 && k == 0) {
            break;
        }

        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                matriz[i][j] = INF;
            }
        }

        for (i = 0; i < m; i++) {
            scanf("%d %d %d", &u, &v, &p);

            if (u >= c && v >= c) {
                matriz[u][v] = p;
                matriz[v][u] = p;
            }
            else if (u >= c && v < c) {
                matriz[u][v] = p;
            }
            else if (u < c && v >= c) {
                matriz[v][u] = p;
            }
            else {
                if (u + 1 == v) {
                    matriz[u][v] = p;
                }
                else if (v + 1 == u) {
                    matriz[v][u] = p;
                }
            }
        }

        printf("%d\n", dijkstra(n, c - 1, k, matriz));
    }

    return 0;
}

