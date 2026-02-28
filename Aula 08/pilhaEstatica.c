/*
 * pilhaEstatica.c
 * Estrutura de Dados — Aula 08
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Pilha com alocação ESTÁTICA (vetor de tamanho fixo).
 *
 * Princípio LIFO — Last-In, First-Out / UEPS:
 *   O último elemento inserido é o primeiro a ser removido.
 *   Todas as operações ocorrem no TOPO (índice n-1 do vetor).
 *
 *  ┌───┬───┬───┬───┬───┐
 *  │ A │ B │ C │   │   │   ← vetor interno
 *  └───┴───┴───┴───┴───┘
 *    0   1   2             n = 3, topo = vet[2] = 'C'
 *
 * Operações primitivas:
 *   push      — empilha (insere no topo)       O(1)
 *   pop       — desempilha (remove do topo)     O(1)
 *   empty     — verifica se está vazia          O(1)
 *   stackTop  — consulta o topo sem remover     O(1)
 *   imprimir  — exibe todos os elementos        O(n)
 *
 * Erros tratados:
 *   overflow  — push em pilha cheia  (n >= MAX)
 *   underflow — pop/top em pilha vazia (n == 0)
 *
 * Aplicação prática:
 *   validarDelimitadores — verifica se (), [] e {} estão
 *   corretamente aninhados em uma expressão (como faz um compilador).
 */

#include <stdio.h>
#include <string.h>

#define MAX 100

/* ──────────────────────────────────────────────────────────────
 * Estrutura
 * ────────────────────────────────────────────────────────────── */
struct pilha {
    char vet[MAX]; /* vetor de armazenamento                  */
    int  n;        /* quantidade de elementos; topo = vet[n-1] */
};

typedef struct pilha Pilha;

/* ──────────────────────────────────────────────────────────────
 * Inicialização
 * ────────────────────────────────────────────────────────────── */
Pilha inicializar() {
    Pilha p;
    p.n = 0;
    return p;
}

/* ──────────────────────────────────────────────────────────────
 * empty — retorna 1 se vazia, 0 caso contrário
 * ────────────────────────────────────────────────────────────── */
int empty(Pilha *p) {
    return (p->n == 0);
}

/* ──────────────────────────────────────────────────────────────
 * stackTop — consulta o topo sem remover
 * Retorna '\0' em caso de underflow.
 * ────────────────────────────────────────────────────────────── */
char stackTop(Pilha *p) {
    if (empty(p)) {
        printf("Erro: pilha vazia (underflow).\n");
        return '\0';
    }
    return p->vet[p->n - 1];
}

/* ──────────────────────────────────────────────────────────────
 * push — empilha um elemento no topo
 * ────────────────────────────────────────────────────────────── */
void push(Pilha *p, char elem) {
    if (p->n >= MAX) {
        printf("Erro: pilha cheia (overflow).\n");
        return;
    }
    p->vet[p->n] = elem;
    p->n++;
}

/* ──────────────────────────────────────────────────────────────
 * pop — remove e retorna o elemento do topo
 * Retorna '\0' em caso de underflow.
 * ────────────────────────────────────────────────────────────── */
char pop(Pilha *p) {
    if (empty(p)) {
        printf("Erro: pilha vazia (underflow).\n");
        return '\0';
    }
    p->n--;
    return p->vet[p->n];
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
    for (int i = p->n - 1; i >= 0; i--) {
        printf("'%c'", p->vet[i]);
        if (i > 0) printf(" | ");
    }
    printf(" ← base  (n = %d)\n", p->n);
}

/* ──────────────────────────────────────────────────────────────
 * Aplicação: validar delimitadores
 *
 * Algoritmo:
 *   Para cada caractere da expressão:
 *     - Se for abridor  ( { [  → push
 *     - Se for fechador ) } ]  → verifica correspondência com topo
 *         → se não corresponde ou pilha vazia → INVÁLIDO
 *         → se corresponde → pop
 *   Ao final: válido somente se a pilha estiver vazia.
 *
 * Retorna 1 se válida, 0 se inválida.
 * ────────────────────────────────────────────────────────────── */
int validarDelimitadores(const char *expr) {
    Pilha p = inicializar();

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];

        /* Empilha abridores */
        if (c == '(' || c == '[' || c == '{') {
            push(&p, c);
        }
        /* Verifica fechadores */
        else if (c == ')' || c == ']' || c == '}') {
            if (empty(&p)) return 0; /* fechador sem abridor correspondente */

            char topo = pop(&p);

            /* O fechador deve corresponder ao abridor do topo */
            if ((c == ')' && topo != '(') ||
                (c == ']' && topo != '[') ||
                (c == '}' && topo != '{')) {
                return 0; /* par incompatível */
            }
        }
        /* Ignora qualquer outro caractere */
    }

    /* Válido somente se todos os abridores foram fechados */
    return empty(&p);
}

/* ──────────────────────────────────────────────────────────────
 * main — demonstração das operações e da aplicação
 * ────────────────────────────────────────────────────────────── */
int main() {
    Pilha p = inicializar();

    /* ── Operações básicas ── */
    printf("=== Operacoes basicas ===\n");
    push(&p, 'A');
    push(&p, 'B');
    push(&p, 'C');
    imprimir(&p);   /* topo → 'C' | 'B' | 'A' ← base  (n = 3) */

    printf("\nstackTop = '%c'\n", stackTop(&p));

    printf("\npop → '%c'\n", pop(&p));
    imprimir(&p);   /* topo → 'B' | 'A' ← base  (n = 2) */

    printf("\npop → '%c'\n", pop(&p));
    printf("pop → '%c'\n", pop(&p));
    imprimir(&p);   /* [ pilha vazia ] */

    printf("\n=== Underflow ===\n");
    pop(&p);        /* Erro: pilha vazia */

    printf("\n=== Overflow ===\n");
    Pilha pFull;
    pFull.n = MAX;
    push(&pFull, 'X');  /* Erro: pilha cheia */

    /* ── Aplicação: validação de delimitadores ── */
    printf("\n=== Validacao de delimitadores ===\n");

    const char *casos[] = {
        "{ ( ) [ ] }",
        "( [ { } ] )",
        "( [ ) ]",
        "{ ( }",
        "( ( ( ) ) )",
        "[ ]  ( )"
    };
    int total = 6;

    for (int i = 0; i < total; i++) {
        int resultado = validarDelimitadores(casos[i]);
        printf("  %-20s → %s\n", casos[i], resultado ? "VALIDA" : "INVALIDA");
    }

    return 0;
}
