/*
 * selectionSort.h
 * Estrutura de Dados — Aula 05
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Declarações para importação em outros módulos.
 */

#ifndef SELECTION_SORT_H
#define SELECTION_SORT_H

/* Troca os elementos nas posições i e j do vetor v */
void swap(int v[], int i, int j);

/* Ordena o vetor v[0..n-1] em ordem crescente — O(n²) */
void selectionSort(int v[], int n);

#endif
