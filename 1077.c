/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Arthur Reis Martins>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1077>>
Data        : 05/12/2026
Objetivo    : Converter de infixa pra pos fixa
Dificuldade : <<<entender como funciona a estrutura de posfixa>>>
Uso de IA   : <<<explicar melhor oq eh posfixa>>>
-------------------------------------------------------------------------- */


#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    char caractere;
    struct No *prox;
} No;

typedef struct {
    No *topo;
} Pilha;

void inicializa(Pilha *p) {
    p->topo = NULL;
}

void push(Pilha *p, char c) {
    No *novo = malloc(sizeof(No));

    novo->caractere = c;
    novo->prox = p->topo;
    p->topo = novo;
}

char pop(Pilha *p) {
    No *aux = p->topo;
    char c = aux->caractere;

    p->topo = aux->prox;
    free(aux);

    return c;
}

char top(Pilha *p) {
    return p->topo->caractere;
}

int vazia(Pilha *p) {
    return p->topo == NULL;
}

int prioridade(char c) {
    if (c == '^')
        return 3;
    if (c == '*' || c == '/')
        return 2;
    if (c == '+' || c == '-')
        return 1;

    return 0;
}

void converte(char exp[]) {
    Pilha p;
    char resp[305];
    int i, j = 0;

    inicializa(&p);

    for (i = 0; exp[i] != '\0' && exp[i] != '\n'; i++) {

        if ((exp[i] >= 'a' && exp[i] <= 'z') ||
            (exp[i] >= 'A' && exp[i] <= 'Z') ||
            (exp[i] >= '0' && exp[i] <= '9')) {

            resp[j++] = exp[i];
        }

        else if (exp[i] == '(') {
            push(&p, exp[i]);
        }

        else if (exp[i] == ')') {
            while (!vazia(&p) && top(&p) != '(')
                resp[j++] = pop(&p);

            if (!vazia(&p))
                pop(&p);
        }

        else {
            while (!vazia(&p) && top(&p) != '(' &&
                   (prioridade(top(&p)) > prioridade(exp[i]) ||
                   (prioridade(top(&p)) == prioridade(exp[i]) && exp[i] != '^'))) {

                resp[j++] = pop(&p);
            }

            push(&p, exp[i]);
        }
    }

    while (!vazia(&p))
        resp[j++] = pop(&p);

    resp[j] = '\0';

    printf("%s\n", resp);
}

int main() {
    int n;
    char exp[305];

    scanf("%d", &n);
    getchar();

    while (n--) {
        fgets(exp, 305, stdin);
        converte(exp);
    }

    return 0;
}

