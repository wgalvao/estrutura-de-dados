/*
 * filaDinamica.c
 * Estrutura de Dados — Aula 11
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Fila com alocação DINÂMICA (lista encadeada com dois ponteiros).
 *
 * Vantagem sobre a implementação estática:
 *   - Sem limite fixo de tamanho (sem overflow por capacidade).
 *   - Memória alocada somente quando necessário.
 *
 * Dois ponteiros mantêm as extremidades em O(1):
 *   inicio → frente da fila (onde ocorre o dequeue)
 *   fim    → fundo da fila  (onde ocorre o enqueue)
 *
 *   inicio                         fim
 *    ↓                              ↓
 *  [A|→] → [B|→] → [C|→] → [D|NULL]
 *
 *   enqueue(E):
 *    inicio                              fim
 *     ↓                                  ↓
 *   [A|→] → [B|→] → [C|→] → [D|→] → [E|NULL]
 *
 *   dequeue() → 'A':
 *    inicio                         fim
 *     ↓                              ↓
 *   [B|→] → [C|→] → [D|→] → [E|NULL]
 *
 * Operações primitivas:
 *   enqueue   — insere no fim (aloca nó e atualiza fim)  O(1)
 *   dequeue   — remove do início (libera nó do inicio)   O(1)
 *   empty     — verifica se inicio == NULL               O(1)
 *   front     — consulta o valor do início sem remover   O(1)
 *   imprimir  — percorre do início ao fim                O(n)
 *   liberar   — libera toda a memória da fila            O(n)
 *
 * Aplicação prática:
 *   buscaLargura — Busca em Largura (BFS) em um grafo representado
 *   por lista de adjacência. A fila garante que os vértices sejam
 *   explorados nível a nível, do mais próximo ao mais distante
 *   da origem — propriedade fundamental do BFS.
 */

#include <stdio.h>
#include <stdlib.h>

/* ──────────────────────────────────────────────────────────────
 * Estrutura do nó
 * ────────────────────────────────────────────────────────────── */
struct no {
    int       valor;
    struct no *prox;
};

typedef struct no No;

/* ──────────────────────────────────────────────────────────────
 * Estrutura da fila (descritor com dois ponteiros)
 * ────────────────────────────────────────────────────────────── */
struct fila {
    No *inicio;  /* frente — onde dequeue ocorre */
    No *fim;     /* fundo  — onde enqueue ocorre */
    int n;
};

typedef struct fila Fila;

/* ──────────────────────────────────────────────────────────────
 * Inicialização
 * ────────────────────────────────────────────────────────────── */
Fila inicializar() {
    Fila f;
    f.inicio = NULL;
    f.fim    = NULL;
    f.n      = 0;
    return f;
}

/* ──────────────────────────────────────────────────────────────
 * empty — retorna 1 se vazia, 0 caso contrário
 * ────────────────────────────────────────────────────────────── */
int empty(Fila *f) {
    return (f->inicio == NULL);
}

/* ──────────────────────────────────────────────────────────────
 * front — consulta o valor do início sem remover
 * Retorna -1 em caso de underflow.
 * ────────────────────────────────────────────────────────────── */
int front(Fila *f) {
    if (empty(f)) {
        printf("Erro: fila vazia (underflow).\n");
        return -1;
    }
    return f->inicio->valor;
}

/* ──────────────────────────────────────────────────────────────
 * enqueue — insere um elemento no fim da fila
 * ────────────────────────────────────────────────────────────── */
void enqueue(Fila *f, int valor) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro: memoria insuficiente.\n");
        exit(1);
    }
    novo->valor = valor;
    novo->prox  = NULL;  /* novo nó sempre vai para o fim */

    if (empty(f)) {
        /* Fila vazia: inicio e fim apontam para o único nó */
        f->inicio = novo;
        f->fim    = novo;
    } else {
        /* Encadeia ao final e avança o ponteiro fim */
        f->fim->prox = novo;
        f->fim       = novo;
    }
    f->n++;
}

/* ──────────────────────────────────────────────────────────────
 * dequeue — remove e retorna o elemento do início da fila
 * Retorna -1 em caso de underflow.
 * ────────────────────────────────────────────────────────────── */
int dequeue(Fila *f) {
    if (empty(f)) {
        printf("Erro: fila vazia (underflow).\n");
        return -1;
    }
    No  *remover = f->inicio;
    int  valor   = remover->valor;
    f->inicio    = remover->prox;  /* inicio avança para o próximo */

    /* Se a fila ficou vazia, fim também deve ser NULL */
    if (f->inicio == NULL)
        f->fim = NULL;

    free(remover);
    f->n--;
    return valor;
}

/* ──────────────────────────────────────────────────────────────
 * imprimir — exibe do início ao fim
 * ────────────────────────────────────────────────────────────── */
void imprimir(Fila *f) {
    if (empty(f)) {
        printf("[ fila vazia ]\n");
        return;
    }
    printf("inicio → ");
    No *aux = f->inicio;
    while (aux != NULL) {
        printf("%d", aux->valor);
        if (aux->prox != NULL) printf(" | ");
        aux = aux->prox;
    }
    printf(" ← fim  (n = %d)\n", f->n);
}

/* ──────────────────────────────────────────────────────────────
 * liberar — libera toda a memória da fila
 * ────────────────────────────────────────────────────────────── */
Fila liberar(Fila f) {
    No *aux;
    while (f.inicio != NULL) {
        aux      = f.inicio->prox;
        free(f.inicio);
        f.inicio = aux;
    }
    f.fim = NULL;
    f.n   = 0;
    return f;
}

/* ──────────────────────────────────────────────────────────────
 * Aplicação: Busca em Largura — BFS (Breadth-First Search)
 *
 * Grafo não-dirigido com 6 vértices (0 a 5), representado
 * por lista de adjacência (vetor de arrays terminados em -1).
 *
 * Grafo de exemplo:
 *         0
 *        / \
 *       1   2
 *      / \   \
 *     3   4   5
 *
 * Lista de adjacência:
 *   0: [1, 2]
 *   1: [0, 3, 4]
 *   2: [0, 5]
 *   3: [1]
 *   4: [1]
 *   5: [2]
 *
 * Algoritmo BFS a partir do vértice origem:
 *   1. Marca origem como visitado e faz enqueue(origem)
 *   2. Enquanto a fila não estiver vazia:
 *        a. v = dequeue()
 *        b. Processa v (imprime)
 *        c. Para cada vizinho w de v não visitado:
 *             marca w como visitado e faz enqueue(w)
 *
 * A fila garante exploração nível a nível (distâncias crescentes).
 * ────────────────────────────────────────────────────────────── */

#define V 6  /* número de vértices */

/* Lista de adjacência: cada linha termina com -1 (sentinela) */
int adj[V][V] = {
    { 1,  2, -1, -1, -1, -1 },  /* 0 */
    { 0,  3,  4, -1, -1, -1 },  /* 1 */
    { 0,  5, -1, -1, -1, -1 },  /* 2 */
    { 1, -1, -1, -1, -1, -1 },  /* 3 */
    { 1, -1, -1, -1, -1, -1 },  /* 4 */
    { 2, -1, -1, -1, -1, -1 },  /* 5 */
};

void buscaLargura(int origem) {
    int visitado[V] = {0};  /* 0 = não visitado, 1 = visitado */
    Fila f = inicializar();

    printf("BFS a partir do vertice %d: ", origem);

    visitado[origem] = 1;
    enqueue(&f, origem);

    while (!empty(&f)) {
        int v = dequeue(&f);
        printf("%d ", v);

        /* Percorre os vizinhos de v */
        for (int i = 0; adj[v][i] != -1; i++) {
            int w = adj[v][i];
            if (!visitado[w]) {
                visitado[w] = 1;
                enqueue(&f, w);
            }
        }
    }
    printf("\n");
    f = liberar(f);
}

/* ──────────────────────────────────────────────────────────────
 * main — demonstração das operações e da aplicação
 * ────────────────────────────────────────────────────────────── */
int main() {
    Fila f = inicializar();

    /* ── Operações básicas ── */
    printf("=== Operacoes basicas ===\n");
    enqueue(&f, 10);
    enqueue(&f, 20);
    enqueue(&f, 30);
    imprimir(&f);   /* inicio → 10 | 20 | 30 ← fim  (n = 3) */

    printf("\nfront = %d\n", front(&f));

    printf("\ndequeue → %d\n", dequeue(&f));
    imprimir(&f);   /* inicio → 20 | 30 ← fim  (n = 2) */

    printf("\ndequeue → %d\n", dequeue(&f));
    printf("dequeue → %d\n",  dequeue(&f));
    imprimir(&f);   /* [ fila vazia ] */

    printf("\n=== Underflow ===\n");
    dequeue(&f);

    /* ── Enqueue após esvaziar (valida ponteiro fim) ── */
    printf("\n=== Re-enqueue apos esvaziar ===\n");
    enqueue(&f, 100);
    enqueue(&f, 200);
    imprimir(&f);   /* inicio → 100 | 200 ← fim  (n = 2) */
    f = liberar(f);

    /* ── Aplicação: BFS ── */
    printf("\n=== Busca em Largura (BFS) ===\n");
    printf("Grafo:\n");
    printf("      0\n");
    printf("     / \\\n");
    printf("    1   2\n");
    printf("   / \\   \\\n");
    printf("  3   4   5\n\n");

    buscaLargura(0);  /* Esperado: 0 1 2 3 4 5 */
    buscaLargura(1);  /* Esperado: 1 0 3 4 2 5 */
    buscaLargura(3);  /* Esperado: 3 1 0 4 2 5 */

    return 0;
}
