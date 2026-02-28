/*
 * selectionSort.c
 * Estrutura de Dados — Aula 05
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Ordenação por Seleção (Selection Sort).
 *
 * Estratégia: a cada passagem i, busca o menor elemento
 * na sublista não ordenada v[i..n-1] e o coloca na posição i.
 *
 * Complexidade: O(n²) em todos os casos (sempre faz n*(n-1)/2
 * comparações, independentemente da ordem inicial).
 */

#include <stdio.h>
#include "selectionSort.h"

/* ──────────────────────────────────────────────────────────────
 * swap — troca dois elementos do vetor
 * ────────────────────────────────────────────────────────────── */
void swap(int v[], int i, int j) {
    int temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

/* ──────────────────────────────────────────────────────────────
 * selectionSort
 * ────────────────────────────────────────────────────────────── */
void selectionSort(int v[], int n) {
    int i, j, indiceMenor;

    for (i = 0; i < n - 1; i++) {
        indiceMenor = i;

        /* Busca o menor da sublista não ordenada */
        for (j = i + 1; j < n; j++) {
            if (v[j] < v[indiceMenor]) {
                indiceMenor = j;
            }
        }

        /* Só troca se encontrou um elemento menor que v[i] */
        if (indiceMenor != i) {
            swap(v, i, indiceMenor);
        }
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
 * main — demonstração
 * ────────────────────────────────────────────────────────────── */
int main() {
    int v[] = {5, 3, 8, 1, 4};
    int n   = 5;

    printf("Antes:  ");
    imprimirVetor(v, n);

    selectionSort(v, n);

    printf("Depois: ");
    imprimirVetor(v, n);   /* esperado: [ 1, 3, 4, 5, 8 ] */

    return 0;
}
