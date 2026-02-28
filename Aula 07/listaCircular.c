/*
 * listaCircular.c
 * Estrutura de Dados — Aula 07
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Lista circular duplamente encadeada com nó de cabeçalho (header).
 *
 * Diferença em relação à lista dupla linear:
 *   - Não há NULL nas extremidades.
 *   - O prox  do último nó aponta para o PRIMEIRO nó.
 *   - O ant   do primeiro nó aponta para o ÚLTIMO nó.
 *   - O nó de cabeçalho (header) é um nó sentinela sem dado útil:
 *     simplifica todas as operações, pois nunca há lista "vazia"
 *     — o header sempre existe e aponta para si mesmo quando vazio.
 *
 * Aplicações típicas:
 *   - Playlist de música em loop
 *   - Escalonador Round Robin de processos
 *   - Buffer circular
 *
 * Operações:
 *   criarHeader     — aloca o nó sentinela e fecha o ciclo   O(1)
 *   estaVazia       — verifica se a lista tem elementos       O(1)
 *   inserirInicio   — insere logo após o header               O(1)
 *   inserirFinal    — insere logo antes do header             O(1)
 *   removerNo       — remove um nó por ponteiro               O(1)
 *   removerChave    — remove o nó com a chave alvo            O(n)
 *   buscar          — retorna ponteiro ao nó ou NULL          O(n)
 *   imprimir        — percorre do header->prox ao header      O(n)
 *   liberar         — libera todos os nós inclusive o header  O(n)
 */

#include <stdio.h>
#include <stdlib.h>

/* ──────────────────────────────────────────────────────────────
 * Estrutura do nó (mesma do duplamente encadeado)
 * ────────────────────────────────────────────────────────────── */
struct lista {
    int          chave;
    struct lista *ant;
    struct lista *prox;
};

typedef struct lista Lista;

/* ──────────────────────────────────────────────────────────────
 * Cria o nó de cabeçalho (header / sentinela)
 * O header aponta prox e ant para si mesmo — lista vazia.
 * ────────────────────────────────────────────────────────────── */
Lista *criarHeader() {
    Lista *header = (Lista *) malloc(sizeof(Lista));
    if (header == NULL) {
        printf("Erro: memoria insuficiente.\n");
        exit(1);
    }
    header->chave = 0;      /* campo sem significado no sentinela */
    header->prox  = header; /* aponta para si mesmo */
    header->ant   = header; /* aponta para si mesmo */
    return header;
}

/* ──────────────────────────────────────────────────────────────
 * Verifica se a lista está vazia
 * Vazia quando header->prox aponta de volta para o próprio header.
 * ────────────────────────────────────────────────────────────── */
int estaVazia(Lista *header) {
    return header->prox == header;
}

/* ──────────────────────────────────────────────────────────────
 * Utilitário interno: aloca e inicializa um novo nó
 * ────────────────────────────────────────────────────────────── */
static Lista *novoNo(int chave) {
    Lista *no = (Lista *) malloc(sizeof(Lista));
    if (no == NULL) {
        printf("Erro: memoria insuficiente.\n");
        exit(1);
    }
    no->chave = chave;
    no->ant   = NULL;
    no->prox  = NULL;
    return no;
}

/* ──────────────────────────────────────────────────────────────
 * Inserção no início — O(1)
 * "Início" = logo após o header (header -> novo -> antigo 1º)
 * ────────────────────────────────────────────────────────────── */
void inserirInicio(Lista *header, int chave) {
    Lista *novo       = novoNo(chave);
    novo->prox        = header->prox;  /* novo aponta para o antigo 1º */
    novo->ant         = header;        /* novo aponta de volta para o header */
    header->prox->ant = novo;          /* antigo 1º aponta de volta para novo */
    header->prox      = novo;          /* header passa a apontar para novo */
}

/* ──────────────────────────────────────────────────────────────
 * Inserção no final — O(1)
 * "Final" = logo antes do header (antigo último -> novo -> header)
 * ────────────────────────────────────────────────────────────── */
void inserirFinal(Lista *header, int chave) {
    Lista *novo       = novoNo(chave);
    novo->ant         = header->ant;   /* novo aponta de volta para o antigo último */
    novo->prox        = header;        /* novo aponta para o header (fecha o ciclo) */
    header->ant->prox = novo;          /* antigo último passa a apontar para novo */
    header->ant       = novo;          /* header passa a ter novo como predecessor */
}

/* ──────────────────────────────────────────────────────────────
 * Remoção por ponteiro — O(1)
 * Nunca remove o header (nó sentinela).
 * ────────────────────────────────────────────────────────────── */
void removerNo(Lista *header, Lista *p) {
    if (p == header) {
        printf("Erro: nao e permitido remover o header.\n");
        return;
    }
    p->ant->prox = p->prox;  /* predecessor pula por cima de p */
    p->prox->ant = p->ant;   /* sucessor aponta de volta para o anterior de p */
    free(p);
}

/* ──────────────────────────────────────────────────────────────
 * Busca por chave — O(n)
 * Percorre do header->prox até chegar de volta ao header.
 * ────────────────────────────────────────────────────────────── */
Lista *buscar(Lista *header, int chaveAlvo) {
    Lista *aux = header->prox;
    while (aux != header) {
        if (aux->chave == chaveAlvo) return aux;
        aux = aux->prox;
    }
    return NULL;
}

/* ──────────────────────────────────────────────────────────────
 * Remoção por chave — O(n) busca + O(1) remoção
 * ────────────────────────────────────────────────────────────── */
void removerChave(Lista *header, int chaveAlvo) {
    Lista *p = buscar(header, chaveAlvo);
    if (p == NULL) {
        printf("Erro: chave %d nao encontrada.\n", chaveAlvo);
        return;
    }
    removerNo(header, p);
}

/* ──────────────────────────────────────────────────────────────
 * Impressão — percorre do header->prox até voltar ao header
 * ────────────────────────────────────────────────────────────── */
void imprimir(Lista *header) {
    if (estaVazia(header)) {
        printf("[ lista vazia ]\n");
        return;
    }

    printf("header <-> ");
    Lista *aux = header->prox;
    while (aux != header) {
        printf("%d", aux->chave);
        if (aux->prox != header) printf(" <-> ");
        aux = aux->prox;
    }
    printf(" <-> (header)\n");
}

/* ──────────────────────────────────────────────────────────────
 * Liberação total — O(n)
 * Libera todos os nós e depois o próprio header.
 * ────────────────────────────────────────────────────────────── */
void liberar(Lista *header) {
    Lista *aux = header->prox;
    while (aux != header) {
        Lista *prox = aux->prox;
        free(aux);
        aux = prox;
    }
    free(header);
}

/* ──────────────────────────────────────────────────────────────
 * main — demonstração
 * ────────────────────────────────────────────────────────────── */
int main() {
    Lista *header = criarHeader();

    /* ── Inserção no final ── */
    printf("=== Insercao no final ===\n");
    inserirFinal(header, 10);
    inserirFinal(header, 20);
    inserirFinal(header, 30);
    imprimir(header);   /* header <-> 10 <-> 20 <-> 30 <-> (header) */

    /* ── Inserção no início ── */
    printf("\n=== Insercao no inicio ===\n");
    inserirInicio(header, 5);
    imprimir(header);   /* header <-> 5 <-> 10 <-> 20 <-> 30 <-> (header) */

    /* ── Natureza circular: prox do último aponta para header ── */
    printf("\n=== Verificacao da circularidade ===\n");
    Lista *ultimo = header->ant;
    printf("ult->chave        = %d\n",  ultimo->chave);
    printf("ult->prox == header? %s\n", (ultimo->prox == header) ? "sim" : "nao");
    printf("header->ant->chave = %d\n", header->ant->chave);

    /* ── Busca ── */
    printf("\n=== Busca pela chave 20 ===\n");
    Lista *encontrado = buscar(header, 20);
    if (encontrado)
        printf("Encontrado: chave = %d\n", encontrado->chave);
    else
        printf("Nao encontrado.\n");

    /* ── Remoção por ponteiro — O(1) ── */
    printf("\n=== Remocao direta por ponteiro (chave 20) ===\n");
    removerNo(header, encontrado);
    imprimir(header);   /* header <-> 5 <-> 10 <-> 30 <-> (header) */

    /* ── Remoção por chave ── */
    printf("\n=== Remocao por chave: inicio (5) ===\n");
    removerChave(header, 5);
    imprimir(header);   /* header <-> 10 <-> 30 <-> (header) */

    printf("\n=== Remocao por chave: fim (30) ===\n");
    removerChave(header, 30);
    imprimir(header);   /* header <-> 10 <-> (header) */

    printf("\n=== Remocao de chave inexistente (99) ===\n");
    removerChave(header, 99);

    /* ── Comportamento circular: simula playlist em loop ── */
    printf("\n=== Simulacao de playlist circular (3 voltas) ===\n");
    Lista *playlist = criarHeader();
    inserirFinal(playlist, 10);
    inserirFinal(playlist, 20);
    inserirFinal(playlist, 30);
    Lista *atual = playlist->prox;
    for (int i = 0; i < 9; i++) {
        printf("  Tocando faixa: %d\n", atual->chave);
        atual = atual->prox;
        if (atual == playlist) atual = atual->prox; /* salta o header e fecha o ciclo */
    }
    liberar(playlist);

    /* ── Liberação ── */
    printf("\n=== Liberacao da memoria ===\n");
    liberar(header);
    printf("Memoria liberada.\n");

    return 0;
}
