/*
 * listaDupla_sem_descritor.c
 * Lista duplamente encadeada linear
 * Versao SEM descritor
 */

#include <stdio.h>
#include <stdlib.h>

/* ─────────────────────────────
 * Estrutura do nó
 * ───────────────────────────── */
struct lista {
    int chave;
    struct lista *ant;
    struct lista *prox;
};

typedef struct lista Lista;

/* ─────────────────────────────
 * Aloca novo nó
 * ───────────────────────────── */
Lista *novoNo(int chave) {
    Lista *no = (Lista *) malloc(sizeof(Lista));
    if (no == NULL) {
        printf("Erro: memoria insuficiente.\n");
        exit(1);
    }
    no->chave = chave;
    no->ant = NULL;
    no->prox = NULL;
    return no;
}

/* ─────────────────────────────
 * Inserir no inicio — O(1)
 * ───────────────────────────── */
Lista *inserirInicio(Lista *head, int chave) {
    Lista *novo = novoNo(chave);

    novo->prox = head;
    if (head != NULL)
        head->ant = novo;

    return novo;  // novo passa a ser o primeiro
}

/* ─────────────────────────────
 * Inserir no final — O(n)
 * ───────────────────────────── */
Lista *inserirFinal(Lista *head, int chave) {
    Lista *novo = novoNo(chave);

    if (head == NULL)
        return novo;

    Lista *aux = head;
    while (aux->prox != NULL)
        aux = aux->prox;

    aux->prox = novo;
    novo->ant = aux;

    return head;
}

/* ─────────────────────────────
 * Buscar por chave — O(n)
 * ───────────────────────────── */
Lista *buscar(Lista *head, int chave) {
    Lista *aux = head;
    while (aux != NULL) {
        if (aux->chave == chave)
            return aux;
        aux = aux->prox;
    }
    return NULL;
}

/* ─────────────────────────────
 * Inserir depois de um nó — O(1)
 * ───────────────────────────── */
Lista *inserirDepois(Lista *head, Lista *p, int chave) {
    if (p == NULL) {
        printf("Erro: no invalido.\n");
        return head;
    }

    Lista *novo = novoNo(chave);

    novo->prox = p->prox;
    novo->ant = p;

    if (p->prox != NULL)
        p->prox->ant = novo;

    p->prox = novo;

    return head;
}

/* ─────────────────────────────
 * Remover por ponteiro — O(1)
 * ───────────────────────────── */
Lista *removerNo(Lista *head, Lista *p) {
    if (p == NULL) {
        printf("Erro: ponteiro invalido.\n");
        return head;
    }

    if (p->ant != NULL)
        p->ant->prox = p->prox;
    else
        head = p->prox;   // p era o primeiro

    if (p->prox != NULL)
        p->prox->ant = p->ant;

    free(p);
    return head;
}

/* ─────────────────────────────
 * Remover por chave — O(n)
 * ───────────────────────────── */
Lista *removerChave(Lista *head, int chave) {
    Lista *p = buscar(head, chave);
    if (p == NULL) {
        printf("Erro: chave %d nao encontrada.\n", chave);
        return head;
    }
    return removerNo(head, p);
}

/* ─────────────────────────────
 * Impressao frente
 * ───────────────────────────── */
void imprimirFrente(Lista *head) {
    if (head == NULL) {
        printf("[ lista vazia ]\n");
        return;
    }

    printf("[ ");
    Lista *aux = head;
    while (aux != NULL) {
        printf("%d", aux->chave);
        if (aux->prox != NULL)
            printf(" <-> ");
        aux = aux->prox;
    }
    printf(" ]\n");
}

/* ─────────────────────────────
 * Impressao reversa
 * ───────────────────────────── */
void imprimirTras(Lista *head) {
    if (head == NULL) {
        printf("[ lista vazia ]\n");
        return;
    }

    Lista *aux = head;
    while (aux->prox != NULL)
        aux = aux->prox;   // vai ate o ultimo

    printf("[ ");
    while (aux != NULL) {
        printf("%d", aux->chave);
        if (aux->ant != NULL)
            printf(" <-> ");
        aux = aux->ant;
    }
    printf(" ] (inverso)\n");
}

/* ─────────────────────────────
 * Liberar memoria
 * ───────────────────────────── */
Lista *liberar(Lista *head) {
    Lista *aux;
    while (head != NULL) {
        aux = head->prox;
        free(head);
        head = aux;
    }
    return NULL;
}

/* ─────────────────────────────
 * main
 * ───────────────────────────── */
int main() {
    Lista *lista = NULL;

    printf("=== Insercao no final ===\n");
    lista = inserirFinal(lista, 10);
    lista = inserirFinal(lista, 20);
    lista = inserirFinal(lista, 30);
    imprimirFrente(lista);

    printf("\n=== Insercao no inicio ===\n");
    lista = inserirInicio(lista, 5);
    imprimirFrente(lista);

    printf("\n=== Insercao depois de 10 ===\n");
    Lista *ref = buscar(lista, 10);
    lista = inserirDepois(lista, ref, 15);
    imprimirFrente(lista);

    printf("\n=== Impressao reversa ===\n");
    imprimirTras(lista);

    printf("\n=== Remocao do 15 ===\n");
    Lista *alvo = buscar(lista, 15);
    lista = removerNo(lista, alvo);
    imprimirFrente(lista);

    printf("\n=== Remocao do inicio (5) ===\n");
    lista = removerChave(lista, 5);
    imprimirFrente(lista);

    printf("\n=== Liberacao ===\n");
    lista = liberar(lista);
    imprimirFrente(lista);

    return 0;
}