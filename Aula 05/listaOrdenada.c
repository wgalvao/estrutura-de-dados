/*
 * listaOrdenada.c
 * Estrutura de Dados — Aula 05
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Lista linear sequencial ordenada pelo campo-chave (inteiro).
 * Operações: inserção ordenada, remoção, busca sequencial,
 *            busca binária e impressão.
 */

#include <stdio.h>

#define MAX 100

/* ──────────────────────────────────────────────────────────────
 * Estrutura
 * ────────────────────────────────────────────────────────────── */
struct lista {
    int chave;
};

typedef struct lista Lista;

/* ──────────────────────────────────────────────────────────────
 * Impressão
 * ────────────────────────────────────────────────────────────── */
void imprimir(Lista L[], int n) {
    printf("[ ");
    for (int i = 0; i < n; i++) {
        printf("%d", L[i].chave);
        if (i < n - 1) printf(", ");
    }
    printf(" ]\n");
}

/* ──────────────────────────────────────────────────────────────
 * Inserção (não ordenada)
 * Insere no final da lista (não mantém ordenação).
 * Retorna o novo tamanho da lista ou -1 se estiver cheia.
 * ────────────────────────────────────────────────────────────── */
int inserir(Lista L[], int n, int novaChave) {
    if (n >= MAX) {
        printf("Erro: lista cheia.\n");
        return -1;
    }

    L[n].chave = novaChave;
    return n + 1;
}

/* ──────────────────────────────────────────────────────────────
 * Inserção ordenada
 * Mantém a lista sempre em ordem crescente de chave.
 * Retorna o novo tamanho da lista ou -1 se estiver cheia.
 * ────────────────────────────────────────────────────────────── */
int inserirOrdenado(Lista L[], int n, int novaChave) {
    if (n >= MAX) {
        printf("Erro: lista cheia.\n");
        return -1;
    }

    /* Encontra a posição de inserção */
    int pos = n;
    for (int i = 0; i < n; i++) {
        if (novaChave < L[i].chave) {
            pos = i;
            break;
        }
    }

    /* Desloca os elementos para abrir espaço */
    for (int i = n; i > pos; i--) {
        L[i] = L[i - 1];
    }

    L[pos].chave = novaChave;
    return n + 1;
}

/* ──────────────────────────────────────────────────────────────
 * Remoção por chave
 * Retorna o novo tamanho da lista ou -1 se não encontrado.
 * ────────────────────────────────────────────────────────────── */
int remover(Lista L[], int n, int chaveAlvo) {
    /* Busca o elemento */
    int pos = -1;
    for (int i = 0; i < n; i++) {
        if (L[i].chave == chaveAlvo) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Erro: chave %d nao encontrada.\n", chaveAlvo);
        return -1;
    }

    /* Compacta a lista */
    for (int i = pos; i < n - 1; i++) {
        L[i] = L[i + 1];
    }

    return n - 1;
}

/* ──────────────────────────────────────────────────────────────
 * Busca sequencial
 * Retorna o índice do elemento ou -1 se não encontrado.
 * Como a lista é ordenada, interrompe cedo ao ultrapassar a chave.
 * ────────────────────────────────────────────────────────────── */
int buscaSequencial(Lista L[], int n, int chaveAlvo) {
    for (int i = 0; i < n; i++) {
        if (L[i].chave == chaveAlvo) return i;
        if (L[i].chave > chaveAlvo)  break; /* impossível encontrar adiante */
    }
    return -1;
}

/* ──────────────────────────────────────────────────────────────
 * Busca binária (só funciona corretamente em lista ordenada)
 * Retorna o índice do elemento ou -1 se não encontrado.
 * Complexidade: O(log n)
 * ────────────────────────────────────────────────────────────── */
int buscaBinaria(Lista L[], int n, int chaveAlvo) {
    int inicio = 0;
    int fim    = n - 1;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;

        if (L[meio].chave == chaveAlvo) return meio;
        if (L[meio].chave < chaveAlvo)  inicio = meio + 1;
        else                             fim    = meio - 1;
    }

    return -1;
}

/* ──────────────────────────────────────────────────────────────
 * main — demonstração das operações
 * ────────────────────────────────────────────────────────────── */
int main() {
    Lista lista[MAX];
    int n = 0;

    /* Inserções ordenadas */
    printf("=== Insercoes ordenadas ===\n");
    // n = inserirOrdenado(lista, n, 40);
    // n = inserirOrdenado(lista, n, 10);
    // n = inserirOrdenado(lista, n, 30);
    // n = inserirOrdenado(lista, n, 20);
    // n = inserirOrdenado(lista, n, 50);
    n = inserir(lista, n, 40);
    n = inserir(lista, n, 10);
    n = inserir(lista, n, 30);
    n = inserir(lista, n, 20);
    n = inserir(lista, n, 50);
    imprimir(lista, n);   /* esperado: [ 10, 20, 30, 40, 50 ] */

    /* Remoção */
    printf("\n=== Remocao da chave 30 ===\n");
    n = remover(lista, n, 30);
    imprimir(lista, n);   /* esperado: [ 10, 20, 40, 50 ] */

    printf("\n=== Tentativa de remocao de chave inexistente (99) ===\n");
    remover(lista, n, 99);

    /* Buscas */
    printf("\n=== Busca sequencial pela chave 20 ===\n");
    int pos = buscaSequencial(lista, n, 20);
    if (pos != -1) printf("Encontrado no indice %d\n", pos);
    else           printf("Nao encontrado\n");

    printf("\n=== Busca binaria pela chave 50 ===\n");
    pos = buscaBinaria(lista, n, 50);
    if (pos != -1) printf("Encontrado no indice %d\n", pos);
    else           printf("Nao encontrado\n");

    printf("\n=== Busca binaria pela chave 30 (removida) ===\n");
    pos = buscaBinaria(lista, n, 30);
    if (pos != -1) printf("Encontrado no indice %d\n", pos);
    else           printf("Nao encontrado\n");

    return 0;
}
