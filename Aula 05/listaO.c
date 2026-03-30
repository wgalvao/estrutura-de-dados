#include <stdio.h>

#define MAX 100

struct lista {
  int chave;
};

typedef struct lista Lista;

void imprimir(Lista L[], int n){
  printf("[ ");
  for (int i = 0; i < n; i++){
    printf("%d", L[i].chave);
    if (i < n -1)
      printf(" -> ");
  }
  printf("] \n");
}

int inserir(Lista L[], int n, int novaChave){
  if (n >= MAX){
    printf("Erro: lista cheia.\n");
    return -1;
  }

  L[n].chave = novaChave;
  return n + 1;
}

int remover(Lista L[], int n, int chaveAlvo){
  /* Busca o elemento */
  int pos = -1;
  for (int i = 0; i < n; i++){
    if (L[i].chave == chaveAlvo){
      pos = i;
      break;
    }
  }

  if (pos == -1){
    printf("Erro: chave %d nao encontrada.\n", chaveAlvo);
    return -1;
  }

  /* Compacta a lista */
  for (int i = pos; i < n - 1; i++){
    L[i] = L[i + 1];
  }

  return n - 1;
}

int buscaSequencial(Lista L[], int n, int chaveAlvo){
  for (int i = 0; i < n; i++){
    if (L[i].chave == chaveAlvo)
      return i;
  }
  return -1;
}

int buscaBinaria(Lista L[], int n, int chaveAlvo){
  int inicio = 0;
  int fim = n - 1;

  while (inicio <= fim){
    int meio = (inicio + fim) / 2;

    if (L[meio].chave == chaveAlvo)
      return meio;
    if (L[meio].chave < chaveAlvo)
      inicio = meio + 1;
    else
      fim = meio - 1;
  }
  return -1;
}


void swap(Lista L[], int i, int j) {
  Lista temp = L[i];
  L[i] = L[j];
  L[j] = temp;
}

void selectionSort(Lista L[], int n) {
  for (int i = 0; i < n - 1; i++) {
    int indiceMenor = i;
    for (int j = i + 1; j < n; j++) {
      if (L[j].chave < L[indiceMenor].chave)
        indiceMenor = j;
    }
    if (indiceMenor != i)
      swap(L, i, indiceMenor);
  }
}

void bubbleSort(Lista L[], int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - 1 - i; j++) {
      if (L[j].chave > L[j + 1].chave)
        swap(L, j, j + 1);
    }
  }
}

void insertionSort(Lista L[], int n) {
  for (int i = 1; i < n; i++) {
    Lista chave = L[i];
    int j = i - 1;
    while (j >= 0 && L[j].chave > chave.chave) {
      L[j + 1] = L[j];
      j--;
    }
    L[j + 1] = chave;
  }
}

int main(){
  Lista lista[MAX];
  int n = 0;

  n = inserir(lista, n, 5);
  n = inserir(lista, n, 3);
  n = inserir(lista, n, 8);
  n = inserir(lista, n, 1);

  imprimir(lista, n);

  int n = remover(lista, n, 8);
  if (n != -1)
    printf("Remocao: chave 8 removida. Novo tamanho da lista: %d\n", removido);
  else
    printf("Remocao: chave 8 nao encontrada.\n");

  imprimir(lista, n);

  int result = buscaSequencial(lista, n, 3);
  if (result != -1)
    printf("Busca sequencial: chave 3 encontrada no índice %d\n", result);
  else
    printf("Busca sequencial: chave 3 nao encontrada.\n");

  int resultBin = buscaBinaria(lista, n, 1);
  if (resultBin != -1)
    printf("Busca binária: chave 3 encontrada no índice %d\n", resultBin);
  else
    printf("Busca binária: chave 3 nao encontrada.\n");

  // imprimir(lista, n);
  // insertionSort(lista, n);
  // imprimir(lista, n);
  // selectionSort(lista, n);
  // imprimir(lista, n); 
  // bubbleSort(lista, n);
  // imprimir(lista, n);



  return 0;
}