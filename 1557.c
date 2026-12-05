
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1557>>
Data        : 05/12/2026
Objetivo    : Montar e imprimir uma matriz quadrada com potencias de 2
Dificuldade : <<<conseguir entender como preencher a matriz seguindo a sequencia das potencias de 2>>>
Uso de IA   : <<<explicar melhor como calcular os valores de cada posicao e alocar a matriz dinamicamente>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    int i, j;
    int **matriz;
    int valor;
    int maior;
    int digitos;
    int espacos;
    int divisor;

    while (scanf("%d", &n) == 1 && n != 0) {
        matriz = malloc(n * sizeof(int *));

        for (i = 0; i < n; i++) {
            matriz[i] = malloc(n * sizeof(int));
        }

        maior = 1;

        for (i = 0; i < 2 * (n - 1); i++) {
            maior = maior * 2;
        }

        digitos = 0;
        divisor = maior;

        while (divisor > 0) {
            digitos++;
            divisor = divisor / 10;
        }

        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                valor = 1;

                if (i + j > 0) {
                    for (espacos = 0; espacos < i + j; espacos++) {
                        valor = valor * 2;
                    }
                }

                matriz[i][j] = valor;
            }
        }

        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                printf("%*d", digitos, matriz[i][j]);

                if (j < n - 1) {
                    printf(" ");
                }
            }

            printf("\n");
        }

        printf("\n");

        for (i = 0; i < n; i++) {
            free(matriz[i]);
        }

        free(matriz);
    }

    return 0;
}

