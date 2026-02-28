/*
 * bubbleSort.c
 * Estrutura de Dados — Aula 05
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Ordenação por Bolha (Bubble Sort) — versão otimizada.
 *
 * Estratégia: compara pares adjacentes e "borbulha" o maior
 * elemento para o final da sublista não ordenada.
 * A flag `houveTroca` permite encerrar antecipadamente quando
 * o vetor já está ordenado.
 *
 * Complexidade:
 *   Pior caso  — O(n²)  (vetor em ordem inversa)
 *   Melhor caso — O(n)  (vetor já ordenado)
 */

#include <stdio.h>
#include "bubbleSort.h"

/* ──────────────────────────────────────────────────────────────
 * swap — troca dois elementos do vetor
 * ────────────────────────────────────────────────────────────── */
void swap(int v[], int i, int j) {
    int temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

/* ──────────────────────────────────────────────────────────────
 * bubbleSort (otimizado com flag houveTroca)
 * ────────────────────────────────────────────────────────────── */
void bubbleSort(int v[], int n) {
    int i, j;
    int houveTroca;

    for (i = 0; i < n - 1; i++) {
        houveTroca = 0;

        /* Cada varredura leva o maior elemento restante ao fim */
        for (j = 0; j < n - 1 - i; j++) {
            if (v[j] > v[j + 1]) {
                swap(v, j, j + 1);
                houveTroca = 1;
            }
        }

        /* Se nenhuma troca ocorreu, o vetor já está ordenado */
        if (!houveTroca) break;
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

    bubbleSort(v, n);

    printf("Depois: ");
    imprimirVetor(v, n);   /* esperado: [ 1, 3, 4, 5, 8 ] */

    /* Melhor caso: vetor já ordenado — apenas 1 varredura */
    printf("\nVetor ja ordenado (melhor caso):\n");
    int vOrdenado[] = {1, 2, 3, 4, 5};
    printf("Antes:  ");
    imprimirVetor(vOrdenado, n);
    bubbleSort(vOrdenado, n);
    printf("Depois: ");
    imprimirVetor(vOrdenado, n);

    return 0;
}
