/*
 * insertionSort.c
 * Estrutura de Dados — Aula 05
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Ordenação por Inserção (Insertion Sort).
 *
 * Estratégia: divide o vetor em parte ordenada (esquerda) e não
 * ordenada (direita). A cada iteração, pega o primeiro elemento
 * da parte não ordenada e o insere na posição correta da parte
 * ordenada deslocando elementos para a direita.
 * Analogia: ordenar cartas de baralho na mão.
 *
 * Complexidade:
 *   Pior caso   — O(n²)  (vetor em ordem inversa)
 *   Melhor caso — O(n)   (vetor já ordenado — nenhum deslocamento)
 */

#include <stdio.h>
#include "insertionSort.h"

/* ──────────────────────────────────────────────────────────────
 * insertionSort
 * Não usa swap: desloca elementos, evitando trocas desnecessárias.
 * ────────────────────────────────────────────────────────────── */
void insertionSort(int v[], int n) {
    int i, j, itemParaInserir;

    for (i = 1; i < n; i++) {
        itemParaInserir = v[i];
        j = i - 1;

        /* Desloca para a direita todos os maiores que itemParaInserir */
        while (j >= 0 && itemParaInserir < v[j]) {
            v[j + 1] = v[j];
            j--;
        }

        /* Insere na posição correta */
        v[j + 1] = itemParaInserir;
    }
}

/* ──────────────────────────────────────────────────────────────
 * Utilitário: imprime o vetor
 * ────────────────────────────────────────────────────────────── */
static void imprimirVetor(int v[], int n) {
    printf("[ ");
    for (int i = 0; i < n; i++) {
        printf("%d", v[i]);
        if (i < n - 1) printf(", ");
    }
    printf(" ]\n");
}

/* ──────────────────────────────────────────────────────────────
 * main — demonstração com rastreamento passo a passo
 * ────────────────────────────────────────────────────────────── */
int main() {
    int v[] = {4, 2, 6, 1, 3};
    int n   = 5;

    printf("Antes:  ");
    imprimirVetor(v, n);

    /* Rastreamento manual para fins didáticos */
    printf("\nRastreamento:\n");
    for (int i = 1; i < n; i++) {
        int itemParaInserir = v[i];
        int j = i - 1;

        while (j >= 0 && itemParaInserir < v[j]) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = itemParaInserir;

        printf("  i=%d (inserindo %d): ", i, itemParaInserir);
        imprimirVetor(v, n);
    }

    printf("\nDepois: ");
    imprimirVetor(v, n);   /* esperado: [ 1, 2, 3, 4, 6 ] */

    return 0;
}
