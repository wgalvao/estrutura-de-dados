/*
 * bubbleSort.h
 * Estrutura de Dados — Aula 05
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Declarações para importação em outros módulos.
 */

#ifndef BUBBLE_SORT_H
#define BUBBLE_SORT_H

/* Troca os elementos nas posições i e j do vetor v */
void swap(int v[], int i, int j);

/*
 * Ordena v[0..n-1] em ordem crescente — O(n²) pior caso.
 * Versão otimizada: encerra antecipadamente se nenhuma troca
 * ocorrer em uma varredura completa (melhor caso: O(n)).
 */
void bubbleSort(int v[], int n);

#endif
