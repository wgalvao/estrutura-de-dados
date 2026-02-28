/*
 * listaEncadeada.c
 * Estrutura de Dados — Aula 06
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Lista encadeada simples com alocação dinâmica de memória.
 *
 * Cada nó armazena um campo-chave inteiro e um ponteiro para
 * o próximo nó. A lista vazia é representada por NULL.
 *
 * Operações implementadas:
 *   - inserirInicio    — insere um nó no início da lista
 *   - inserirFinal     — insere um nó no final da lista
 *   - inserirPosicao   — insere um nó em uma posição específica
 *   - buscar           — percorre e retorna o nó com a chave alvo
 *   - remover          — remove o nó com a chave alvo e libera memória
 *   - imprimir         — percorre e exibe todos os elementos
 *   - liberar          — libera toda a memória da lista
 */

#include <stdio.h>
#include <stdlib.h>

/* ──────────────────────────────────────────────────────────────
 * Estrutura do nó
 * Struct auto-referenciada: contém dado + ponteiro para o próximo.
 * ────────────────────────────────────────────────────────────── */
struct lista {
    int chave;
    struct lista *prox;
};

typedef struct lista Lista;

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
    no->prox  = NULL;
    return no;
}

/* ──────────────────────────────────────────────────────────────
 * Impressão — percorre do início ao fim
 * ────────────────────────────────────────────────────────────── */
void imprimir(Lista *l) {
    if (l == NULL) {
        printf("[ lista vazia ]\n");
        return;
    }

    Lista *aux = l;
    printf("[ ");
    while (aux != NULL) {
        printf("%d", aux->chave);
        if (aux->prox != NULL) printf(" -> ");
        aux = aux->prox;
    }
    printf(" ]\n");
}

/* ──────────────────────────────────────────────────────────────
 * Inserção no início — O(1)
 * O novo nó passa a ser a nova cabeça da lista.
 * Retorna o ponteiro para o novo início.
 * ────────────────────────────────────────────────────────────── */
Lista *inserirInicio(Lista *l, int chave) {
    Lista *novo = novoNo(chave);
    novo->prox  = l;   /* aponta para o antigo primeiro nó */
    return novo;       /* novo nó é o novo início */
}

/* ──────────────────────────────────────────────────────────────
 * Inserção no final — O(n)
 * Percorre até o último nó e encadeia o novo.
 * Retorna o ponteiro para o início (inalterado, exceto se vazia).
 * ────────────────────────────────────────────────────────────── */
Lista *inserirFinal(Lista *l, int chave) {
    Lista *novo = novoNo(chave);

    /* Lista vazia: novo nó é o primeiro e o único */
    if (l == NULL) return novo;

    /* Percorre até o último nó */
    Lista *aux = l;
    while (aux->prox != NULL) {
        aux = aux->prox;
    }

    aux->prox = novo;  /* encadeia ao final */
    return l;
}

/* ──────────────────────────────────────────────────────────────
 * Inserção em posição específica — O(n)
 * Posições são 1-indexadas (posicao == 1 equivale ao início).
 * Se a posição ultrapassar o tamanho, insere no final.
 * Retorna o ponteiro para o início da lista.
 * ────────────────────────────────────────────────────────────── */
Lista *inserirPosicao(Lista *l, int chave, int posicao) {
    if (posicao <= 1) return inserirInicio(l, chave);

    Lista *novo = novoNo(chave);
    Lista *aux  = l;
    int   atual = 1;

    /* Avança até o nó ANTES da posição desejada */
    while (aux->prox != NULL && atual < posicao - 1) {
        aux = aux->prox;
        atual++;
    }

    /* Encadeia o novo nó entre aux e aux->prox */
    novo->prox = aux->prox;
    aux->prox  = novo;

    return l;
}

/* ──────────────────────────────────────────────────────────────
 * Busca — O(n)
 * Percorre a lista e retorna o ponteiro para o nó com chaveAlvo,
 * ou NULL se não encontrado.
 * ────────────────────────────────────────────────────────────── */
Lista *buscar(Lista *l, int chaveAlvo) {
    Lista *aux = l;

    while (aux != NULL) {
        if (aux->chave == chaveAlvo) return aux;
        aux = aux->prox;
    }

    return NULL;
}

/* ──────────────────────────────────────────────────────────────
 * Remoção por chave — O(n)
 * Libera a memória do nó removido com free().
 * Retorna o ponteiro para o início (pode mudar se remover o 1º).
 * ────────────────────────────────────────────────────────────── */
Lista *remover(Lista *l, int chaveAlvo) {
    if (l == NULL) {
        printf("Erro: lista vazia.\n");
        return NULL;
    }

    /* Caso especial: remoção do primeiro nó */
    if (l->chave == chaveAlvo) {
        Lista *remover = l;
        l = l->prox;       /* novo início é o segundo nó */
        free(remover);
        return l;
    }

    /* Busca o nó ANTERIOR ao que será removido */
    Lista *anterior = l;
    while (anterior->prox != NULL) {
        if (anterior->prox->chave == chaveAlvo) break;
        anterior = anterior->prox;
    }

    /* Chave não encontrada */
    if (anterior->prox == NULL) {
        printf("Erro: chave %d nao encontrada.\n", chaveAlvo);
        return l;
    }

    /* Desencadeia e libera o nó */
    Lista *alvo  = anterior->prox;
    anterior->prox = alvo->prox;
    free(alvo);

    return l;
}

/* ──────────────────────────────────────────────────────────────
 * Liberação completa — O(n)
 * Percorre toda a lista liberando cada nó com free().
 * Deve ser chamada ao encerrar o programa.
 * ────────────────────────────────────────────────────────────── */
Lista *liberar(Lista *l) {
    Lista *aux;

    while (l != NULL) {
        aux = l->prox;
        free(l);
        l = aux;
    }

    return NULL;
}

/* ──────────────────────────────────────────────────────────────
 * main — demonstração de todas as operações
 * ────────────────────────────────────────────────────────────── */
int main() {
    Lista *l = NULL;

    /* ── Inserção no final ── */
    printf("=== Insercao no final ===\n");
    l = inserirFinal(l, 10);
    l = inserirFinal(l, 20);
    l = inserirFinal(l, 30);
    imprimir(l);   /* [ 10 -> 20 -> 30 ] */

    /* ── Inserção no início ── */
    printf("\n=== Insercao no inicio ===\n");
    l = inserirInicio(l, 5);
    imprimir(l);   /* [ 5 -> 10 -> 20 -> 30 ] */

    /* ── Inserção em posição específica ── */
    printf("\n=== Insercao na posicao 3 (chave 15) ===\n");
    l = inserirPosicao(l, 15, 3);
    imprimir(l);   /* [ 5 -> 10 -> 15 -> 20 -> 30 ] */

    /* ── Busca ── */
    printf("\n=== Busca pela chave 15 ===\n");
    Lista *encontrado = buscar(l, 15);
    if (encontrado != NULL)
        printf("No encontrado: chave = %d\n", encontrado->chave);
    else
        printf("Chave nao encontrada.\n");

    printf("\n=== Busca pela chave 99 (inexistente) ===\n");
    encontrado = buscar(l, 99);
    if (encontrado != NULL)
        printf("No encontrado: chave = %d\n", encontrado->chave);
    else
        printf("Chave nao encontrada.\n");

    /* ── Remoção ── */
    printf("\n=== Remocao da chave 15 (meio) ===\n");
    l = remover(l, 15);
    imprimir(l);   /* [ 5 -> 10 -> 20 -> 30 ] */

    printf("\n=== Remocao da chave 5 (inicio) ===\n");
    l = remover(l, 5);
    imprimir(l);   /* [ 10 -> 20 -> 30 ] */

    printf("\n=== Remocao da chave 30 (fim) ===\n");
    l = remover(l, 30);
    imprimir(l);   /* [ 10 -> 20 ] */

    printf("\n=== Tentativa de remocao de chave inexistente (99) ===\n");
    l = remover(l, 99);

    /* ── Liberação total ── */
    printf("\n=== Liberacao de toda a memoria ===\n");
    l = liberar(l);
    imprimir(l);   /* [ lista vazia ] */

    return 0;
}
