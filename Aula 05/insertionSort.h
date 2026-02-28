/*
 * insertionSort.h
 * Estrutura de Dados — Aula 05
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Declarações para importação em outros módulos.
 */

#ifndef INSERTION_SORT_H
#define INSERTION_SORT_H

/*
 * Ordena v[0..n-1] em ordem crescente — O(n²) pior caso.
 * Analogia do baralho: insere cada carta na posição correta
 * dentro da mão já ordenada.
 * Melhor caso: O(n) quando o vetor já está (ou está quase) ordenado.
 */
void insertionSort(int v[], int n);

#endif
