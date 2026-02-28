/*
 * pilhaDinamica.c
 * Estrutura de Dados — Aula 08
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Pilha com alocação DINÂMICA (lista encadeada).
 *
 * Vantagem sobre a implementação estática:
 *   - Sem limite fixo de tamanho (sem overflow por capacidade).
 *   - Memória alocada somente quando necessário.
 *
 * O topo da pilha é sempre o PRIMEIRO nó da lista.
 * push → inserirInicio   (O(1))
 * pop  → removerInicio   (O(1))
 *
 *   topo
 *    ↓
 *  [C|→] → [B|→] → [A|NULL]   (empilhados A, B, C nessa ordem)
 *
 * Operações primitivas:
 *   push      — empilha (aloca nó e insere no início)   O(1)
 *   pop       — desempilha (remove o primeiro nó)        O(1)
 *   empty     — verifica se topo == NULL                 O(1)
 *   stackTop  — consulta o valor do topo sem remover     O(1)
 *   imprimir  — percorre do topo à base                  O(n)
 *   liberar   — libera toda a memória da pilha           O(n)
 *
 * Aplicação prática:
 *   avaliarPosFixa — avalia expressões em notação pós-fixa
 *   (Notação Polonesa Reversa / RPN).
 *
 *   Exemplo: "3 4 + 2 *"
 *     Lê 3  → push(3)
 *     Lê 4  → push(4)
 *     Lê +  → pop(4), pop(3), push(3+4=7)
 *     Lê 2  → push(2)
 *     Lê *  → pop(2), pop(7), push(7*2=14)
 *     Resultado: 14
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/* ──────────────────────────────────────────────────────────────
 * Estrutura do nó
 * ────────────────────────────────────────────────────────────── */
struct lista {
    double        valor;
    struct lista *prox;
};

typedef struct lista Lista;

/* ──────────────────────────────────────────────────────────────
 * Estrutura da pilha (descritor)
 * ────────────────────────────────────────────────────────────── */
struct pilha {
    Lista *topo;
    int    n;
};

typedef struct pilha Pilha;

/* ──────────────────────────────────────────────────────────────
 * Inicialização
 * ────────────────────────────────────────────────────────────── */
Pilha inicializar() {
    Pilha p;
    p.topo = NULL;
    p.n    = 0;
    return p;
}

/* ──────────────────────────────────────────────────────────────
 * empty — retorna 1 se vazia, 0 caso contrário
 * ────────────────────────────────────────────────────────────── */
int empty(Pilha *p) {
    return (p->topo == NULL);
}

/* ──────────────────────────────────────────────────────────────
 * stackTop — consulta o valor do topo sem remover
 * ────────────────────────────────────────────────────────────── */
double stackTop(Pilha *p) {
    if (empty(p)) {
        printf("Erro: pilha vazia (underflow).\n");
        return 0.0;
    }
    return p->topo->valor;
}

/* ──────────────────────────────────────────────────────────────
 * push — empilha: aloca um nó e insere no início da lista
 * ────────────────────────────────────────────────────────────── */
void push(Pilha *p, double valor) {
    Lista *novo = (Lista *) malloc(sizeof(Lista));
    if (novo == NULL) {
        printf("Erro: memoria insuficiente.\n");
        exit(1);
    }
    novo->valor = valor;
    novo->prox  = p->topo; /* novo aponta para o antigo topo */
    p->topo     = novo;    /* topo passa a ser o novo nó */
    p->n++;
}

/* ──────────────────────────────────────────────────────────────
 * pop — desempilha: remove o nó do topo e libera memória
 * ────────────────────────────────────────────────────────────── */
double pop(Pilha *p) {
    if (empty(p)) {
        printf("Erro: pilha vazia (underflow).\n");
        return 0.0;
    }
    Lista  *remover = p->topo;
    double  valor   = remover->valor;
    p->topo = remover->prox; /* topo avança para o próximo */
    free(remover);
    p->n--;
    return valor;
}

/* ──────────────────────────────────────────────────────────────
 * imprimir — exibe do topo para a base
 * ────────────────────────────────────────────────────────────── */
void imprimir(Pilha *p) {
    if (empty(p)) {
        printf("[ pilha vazia ]\n");
        return;
    }
    printf("topo → ");
    Lista *aux = p->topo;
    while (aux != NULL) {
        printf("%.4g", aux->valor);
        if (aux->prox != NULL) printf(" | ");
        aux = aux->prox;
    }
    printf(" ← base  (n = %d)\n", p->n);
}

/* ──────────────────────────────────────────────────────────────
 * liberar — libera toda a memória da pilha
 * ────────────────────────────────────────────────────────────── */
Pilha liberar(Pilha p) {
    Lista *aux;
    while (p.topo != NULL) {
        aux    = p.topo->prox;
        free(p.topo);
        p.topo = aux;
    }
    p.n = 0;
    return p;
}

/* ──────────────────────────────────────────────────────────────
 * Aplicação: calculadora pós-fixa (Notação Polonesa Reversa)
 *
 * Algoritmo:
 *   Para cada token da expressão separado por espaço:
 *     - Se for número  → push
 *     - Se for operador (+, -, *, /)
 *         → pop b (segundo operando)
 *         → pop a (primeiro operando)
 *         → push(a op b)
 *   Resultado final: pop() da pilha.
 *
 * Limitação didática: operandos são inteiros simples
 *   separados por espaço (ex.: "3 4 + 2 *").
 * ────────────────────────────────────────────────────────────── */
double avaliarPosFixa(const char *expr) {
    Pilha p = inicializar();

    /* Copia a expressão para tokenizar sem alterar o original */
    char buffer[256];
    strncpy(buffer, expr, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    char *token = strtok(buffer, " ");

    while (token != NULL) {
        /* Verifica se o token é um número (inclui negativos) */
        char *fim;
        double num = strtod(token, &fim);

        if (*fim == '\0') {
            /* Token é um número válido */
            push(&p, num);
        } else if (strlen(token) == 1 &&
                   (token[0] == '+' || token[0] == '-' ||
                    token[0] == '*' || token[0] == '/')) {

            if (p.n < 2) {
                printf("Erro: operandos insuficientes para '%c'.\n", token[0]);
                p = liberar(p);
                return 0.0;
            }

            double b = pop(&p); /* segundo operando (empilhado por último) */
            double a = pop(&p); /* primeiro operando */
            double resultado;

            switch (token[0]) {
                case '+': resultado = a + b; break;
                case '-': resultado = a - b; break;
                case '*': resultado = a * b; break;
                case '/':
                    if (b == 0.0) {
                        printf("Erro: divisao por zero.\n");
                        p = liberar(p);
                        return 0.0;
                    }
                    resultado = a / b;
                    break;
                default: resultado = 0.0;
            }

            push(&p, resultado);
        } else {
            printf("Erro: token desconhecido '%s'.\n", token);
        }

        token = strtok(NULL, " ");
    }

    if (p.n != 1) {
        printf("Erro: expressao pos-fixa mal formada.\n");
        p = liberar(p);
        return 0.0;
    }

    double resultado = pop(&p);
    p = liberar(p);
    return resultado;
}

/* ──────────────────────────────────────────────────────────────
 * main — demonstração das operações e da aplicação
 * ────────────────────────────────────────────────────────────── */
int main() {
    Pilha p = inicializar();

    /* ── Operações básicas ── */
    printf("=== Operacoes basicas ===\n");
    push(&p, 10);
    push(&p, 20);
    push(&p, 30);
    imprimir(&p);   /* topo → 30 | 20 | 10 ← base  (n = 3) */

    printf("\nstackTop = %.4g\n", stackTop(&p));

    printf("\npop → %.4g\n", pop(&p));
    imprimir(&p);   /* topo → 20 | 10 ← base  (n = 2) */

    printf("\npop → %.4g\n", pop(&p));
    printf("pop → %.4g\n",  pop(&p));
    imprimir(&p);   /* [ pilha vazia ] */

    printf("\n=== Underflow ===\n");
    pop(&p);

    /* ── Aplicação: calculadora pós-fixa ── */
    printf("\n=== Calculadora pos-fixa (RPN) ===\n");

    /* Formato: "operandos e operadores separados por espaço"    */
    /*  Expressão infixa equivalente indicada no comentário      */
    struct { const char *expr; double esperado; } casos[] = {
        { "3 4 +",         7  },   /* 3 + 4           = 7  */
        { "3 4 + 2 *",    14  },   /* (3 + 4) * 2     = 14 */
        { "5 1 2 + 4 * + 3 -", 14},/* 5+((1+2)*4)-3   = 14 */
        { "15 7 1 1 + - / 3 * 2 1 1 + + -", 5 }, /* clássico */
        { "10 2 /",         5  },   /* 10 / 2          = 5  */
        { "9 3 - 4 2 * +",  14 },   /* (9-3) + (4*2)   = 14 */
    };
    int total = 6;

    for (int i = 0; i < total; i++) {
        double res = avaliarPosFixa(casos[i].expr);
        printf("  %-35s = %.4g  %s\n",
               casos[i].expr, res,
               (res == casos[i].esperado) ? "✓" : "✗");
    }

    return 0;
}
