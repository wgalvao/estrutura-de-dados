/*
 * filaEstatica.c
 * Estrutura de Dados — Aula 11
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Fila com alocação ESTÁTICA (vetor circular de tamanho fixo).
 *
 * Princípio FIFO — First-In, First-Out / PEPS:
 *   O primeiro elemento inserido é o primeiro a ser removido.
 *   Inserções ocorrem no FIM; remoções ocorrem no INÍCIO.
 *
 * Por que vetor CIRCULAR?
 *   Em um vetor linear, após N remoções o espaço do início fica
 *   desperdiçado e o fim chega ao limite mesmo com posições livres.
 *   O truque circular usa aritmética de módulo para "dar a volta":
 *     inicio = (inicio + 1) % MAX   (ao remover)
 *     fim    = (fim    + 1) % MAX   (ao inserir)
 *
 *  Estado inicial:  inicio=0, fim=0, n=0
 *  Após enqueue(A,B,C):
 *   ┌───┬───┬───┬───┬───┐
 *   │ A │ B │ C │   │   │    inicio=0, fim=3, n=3
 *   └───┴───┴───┴───┴───┘
 *     ↑               ↑
 *   inicio           fim
 *
 *  Após dequeue() → 'A':
 *   ┌───┬───┬───┬───┬───┐
 *   │   │ B │ C │   │   │    inicio=1, fim=3, n=2
 *   └───┴───┴───┴───┴───┘
 *         ↑         ↑
 *       inicio     fim
 *
 * Operações primitivas:
 *   enqueue   — insere no fim                O(1)
 *   dequeue   — remove do início             O(1)
 *   empty     — verifica se está vazia       O(1)
 *   full      — verifica se está cheia       O(1)
 *   front     — consulta o início sem remover O(1)
 *   imprimir  — exibe todos os elementos     O(n)
 *
 * Erros tratados:
 *   overflow  — enqueue em fila cheia  (n >= MAX)
 *   underflow — dequeue/front em fila vazia (n == 0)
 *
 * Aplicação prática:
 *   simularAtendimento — simula uma fila de banco com chegadas
 *   e atendimentos, calculando o tempo médio de espera.
 */

#include <stdio.h>
#include <string.h>

#define MAX 10

/* ──────────────────────────────────────────────────────────────
 * Estrutura
 * ────────────────────────────────────────────────────────────── */
struct fila {
    int vet[MAX];  /* vetor circular de armazenamento            */
    int inicio;    /* índice do primeiro elemento (frente)       */
    int fim;       /* índice da próxima posição livre (inserção) */
    int n;         /* quantidade de elementos                    */
};

typedef struct fila Fila;

/* ──────────────────────────────────────────────────────────────
 * Inicialização
 * ────────────────────────────────────────────────────────────── */
Fila inicializar() {
    Fila f;
    f.inicio = 0;
    f.fim    = 0;
    f.n      = 0;
    return f;
}

/* ──────────────────────────────────────────────────────────────
 * empty — retorna 1 se vazia, 0 caso contrário
 * ────────────────────────────────────────────────────────────── */
int empty(Fila *f) {
    return (f->n == 0);
}

/* ──────────────────────────────────────────────────────────────
 * full — retorna 1 se cheia, 0 caso contrário
 * ────────────────────────────────────────────────────────────── */
int full(Fila *f) {
    return (f->n == MAX);
}

/* ──────────────────────────────────────────────────────────────
 * front — consulta o início da fila sem remover
 * Retorna -1 em caso de underflow.
 * ────────────────────────────────────────────────────────────── */
int front(Fila *f) {
    if (empty(f)) {
        printf("Erro: fila vazia (underflow).\n");
        return -1;
    }
    return f->vet[f->inicio];
}

/* ──────────────────────────────────────────────────────────────
 * enqueue — insere um elemento no fim da fila
 * ────────────────────────────────────────────────────────────── */
void enqueue(Fila *f, int elem) {
    if (full(f)) {
        printf("Erro: fila cheia (overflow).\n");
        return;
    }
    f->vet[f->fim] = elem;
    f->fim = (f->fim + 1) % MAX;  /* avança circularmente */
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
    int elem    = f->vet[f->inicio];
    f->inicio   = (f->inicio + 1) % MAX;  /* avança circularmente */
    f->n--;
    return elem;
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
    for (int i = 0; i < f->n; i++) {
        int idx = (f->inicio + i) % MAX;
        printf("%d", f->vet[idx]);
        if (i < f->n - 1) printf(" | ");
    }
    printf(" ← fim  (n = %d)\n", f->n);
}

/* ──────────────────────────────────────────────────────────────
 * Aplicação: simulação de fila de atendimento
 *
 * Modela uma fila de banco onde cada cliente é identificado
 * por sua senha (número) e pelo instante de chegada (minuto).
 * O atendimento dura um tempo fixo por cliente.
 * Ao final, calcula o tempo médio de espera.
 *
 * Algoritmo simplificado:
 *   Para cada cliente (em ordem de chegada):
 *     1. enqueue(senha)
 *     2. Simula passagem do tempo
 *   Para cada cliente na fila:
 *     1. dequeue → atende o cliente
 *     2. Calcula espera = instante_atendimento - instante_chegada
 *   Exibe tempo médio de espera.
 * ────────────────────────────────────────────────────────────── */
void simularAtendimento() {
    Fila f = inicializar();

    /* Clientes: {senha, minuto_de_chegada} */
    int senhas[]   = { 101, 102, 103, 104, 105 };
    int chegadas[] = {   0,   3,   5,   7,  10 };
    int tempo_atendimento = 4; /* minutos por cliente */
    int total = 5;

    printf("=== Simulacao de Fila de Atendimento ===\n");
    printf("Tempo de atendimento por cliente: %d min\n\n", tempo_atendimento);

    /* Chegada de todos os clientes */
    printf("Chegadas:\n");
    for (int i = 0; i < total; i++) {
        enqueue(&f, senhas[i]);
        printf("  Senha %-3d entrou na fila no minuto %d\n",
               senhas[i], chegadas[i]);
    }

    printf("\nFila antes do atendimento: ");
    imprimir(&f);

    /* Atendimento (FIFO) */
    printf("\nAtendimentos:\n");
    int tempo_atual = 0;
    int espera_total = 0;
    int atendidos = 0;

    for (int i = 0; i < total; i++) {
        /* O caixa atende a partir do momento que o cliente chegou
         * (ou quando o caixa ficou livre, o que ocorrer depois)  */
        if (tempo_atual < chegadas[i])
            tempo_atual = chegadas[i];

        int espera = tempo_atual - chegadas[i];
        espera_total += espera;
        atendidos++;

        int senha = dequeue(&f);
        printf("  Senha %-3d | chegou: %2d min | inicio atend.: %2d min"
               " | espera: %d min\n",
               senha, chegadas[i], tempo_atual, espera);

        tempo_atual += tempo_atendimento;
    }

    printf("\nFila apos atendimentos: ");
    imprimir(&f);
    printf("Tempo medio de espera: %.1f min\n",
           (double) espera_total / atendidos);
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
    dequeue(&f);    /* Erro: fila vazia */

    printf("\n=== Overflow ===\n");
    Fila fFull;
    fFull.n = MAX;
    enqueue(&fFull, 99);  /* Erro: fila cheia */

    /* ── Comportamento circular ── */
    printf("\n=== Comportamento circular ===\n");
    Fila fc = inicializar();
    for (int i = 1; i <= 5; i++) enqueue(&fc, i * 10);
    imprimir(&fc);                  /* 10 | 20 | 30 | 40 | 50 */
    printf("dequeue → %d\n", dequeue(&fc));
    printf("dequeue → %d\n", dequeue(&fc));
    enqueue(&fc, 60);
    enqueue(&fc, 70);
    imprimir(&fc);                  /* 30 | 40 | 50 | 60 | 70 */
    printf("inicio=%d  fim=%d  n=%d\n", fc.inicio, fc.fim, fc.n);

    /* ── Aplicação ── */
    printf("\n");
    simularAtendimento();

    return 0;
}
