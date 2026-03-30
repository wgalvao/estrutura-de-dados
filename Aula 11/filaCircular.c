#include <stdio.h>

#define MAX 5

/* Estrutura da fila circular */
typedef struct {
    int vet[MAX];   // vetor de armazenamento
    int inicio;     // índice do primeiro elemento
    int fim;        // índice da próxima posição livre
    int n;          // quantidade de elementos
} Fila;

/* Inicializa a fila */
Fila inicializar() {
    Fila f;
    f.inicio = 0;
    f.fim = 0;
    f.n = 0;
    return f;
}

/* Verifica se a fila está vazia */
int empty(Fila *f) {
    return (f->n == 0);
}

/* Verifica se a fila está cheia */
int isFull(Fila *f) {
    return (f->n == MAX);
}

/* Retorna o elemento da frente sem remover */
int front(Fila *f) {
    if (empty(f)) {
        printf("Erro: fila vazia (underflow).\n");
        return -1;
    }
    return f->vet[f->inicio];
}

/* Insere elemento no fim da fila */
void enfileirar(Fila *f, int elem) {
    if (isFull(f)) {
        printf("Erro: fila cheia (overflow).\n");
        return; // IMPORTANTE: evita corrupção
    }

    f->vet[f->fim] = elem;
    f->fim = (f->fim + 1) % MAX;  // avanço circular
    f->n++;
}

/* Remove e retorna o elemento da frente */
int desenfileirar(Fila *f) {
    if (empty(f)) {
        printf("Erro: fila vazia (underflow).\n");
        return -1;
    }

    int elem = f->vet[f->inicio];
    f->inicio = (f->inicio + 1) % MAX;  // avanço circular
    f->n--;

    return elem;
}

/* Imprime a fila */
void imprimir(Fila *f) {
    if (empty(f)) {
        printf("[fila vazia]\n");
        return;
    }

    printf("\nInicio -> ");

    for (int i = 0; i < f->n; i++) {
        int idx = (f->inicio + i) % MAX;
        printf("%d", f->vet[idx]);

        if (i < f->n - 1)
            printf(" | ");
    }

    printf(" <- Fim (n = %d)\n", f->n);
}

/* Programa principal */
int main() {
    Fila f = inicializar();

    enfileirar(&f, 10);
    enfileirar(&f, 20);
    enfileirar(&f, 30);
    enfileirar(&f, 40);
    enfileirar(&f, 50);

    imprimir(&f);

    printf("Elemento removido: %d\n", desenfileirar(&f));
    printf("Elemento removido: %d\n", desenfileirar(&f));

    imprimir(&f);

    enfileirar(&f, 11);
    enfileirar(&f, 16);

    imprimir(&f);

    return 0;
}