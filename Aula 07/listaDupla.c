/*
 * listaDupla.c
 * Estrutura de Dados — Aula 07
 * UNITINS — Tecnologia em Análise e Desenvolvimento de Sistemas
 *
 * Lista duplamente encadeada linear com Descritor.
 *
 * Cada nó possui dois ponteiros:
 *   ant  → aponta para o nó predecessor
 *   prox → aponta para o nó sucessor
 *
 * O Descritor é uma struct externa que mantém:
 *   prim → ponteiro para o primeiro nó
 *   ult  → ponteiro para o último nó
 *   n    → quantidade de elementos
 *
 * Vantagens em relação à lista simples:
 *   - Navegação bidirecional (frente e trás)
 *   - Remoção direta por ponteiro em O(1), sem percurso desde o início
 *
 * Operações:
 *   inserirInicio   — insere no início         O(1)
 *   inserirFinal    — insere no final           O(1)  ← via descritor
 *   inserirDepois   — insere após um nó dado    O(1)
 *   removerNo       — remove por ponteiro       O(1)  ← vantagem da dupla
 *   removerChave    — remove pela chave         O(n) busca + O(1) remoção
 *   buscar          — retorna ponteiro ao nó    O(n)
 *   imprimirFrente  — percorre ant→prox         O(n)
 *   imprimirTras    — percorre prox→ant         O(n)
 *   liberar         — libera toda a memória     O(n)
 */

#include <stdio.h>
#include <stdlib.h>

/* ──────────────────────────────────────────────────────────────
 * Estrutura do nó (duplamente encadeado)
 * ────────────────────────────────────────────────────────────── */
struct lista {
    int          chave;
    struct lista *ant;
    struct lista *prox;
};

typedef struct lista Lista;

/* ──────────────────────────────────────────────────────────────
 * Descritor — metadados externos à lista
 * ────────────────────────────────────────────────────────────── */
struct descritor {
    Lista *prim;
    Lista *ult;
    int    n;
};

typedef struct descritor Descritor;

/* ──────────────────────────────────────────────────────────────
 * Inicializa o descritor (lista vazia)
 * ────────────────────────────────────────────────────────────── */
Descritor inicializar() {
    Descritor d;
    d.prim = NULL;
    d.ult  = NULL;
    d.n    = 0;
    return d;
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
 * Impressão da frente para o fundo (ant → prox)
 * ────────────────────────────────────────────────────────────── */
void imprimirFrente(Descritor d) {
    if (d.prim == NULL) {
        printf("[ lista vazia ] (n = 0)\n");
        return;
    }
    printf("[ ");
    Lista *aux = d.prim;
    while (aux != NULL) {
        printf("%d", aux->chave);
        if (aux->prox != NULL) printf(" <-> ");
        aux = aux->prox;
    }
    printf(" ]  (n = %d)\n", d.n);
}

/* ──────────────────────────────────────────────────────────────
 * Impressão do fundo para a frente (prox → ant)
 * Só é possível graças ao ponteiro ant — vantagem da lista dupla.
 * ────────────────────────────────────────────────────────────── */
void imprimirTras(Descritor d) {
    if (d.ult == NULL) {
        printf("[ lista vazia ]\n");
        return;
    }
    printf("[ ");
    Lista *aux = d.ult;
    while (aux != NULL) {
        printf("%d", aux->chave);
        if (aux->ant != NULL) printf(" <-> ");
        aux = aux->ant;
    }
    printf(" ]  (inverso)\n");
}

/* ──────────────────────────────────────────────────────────────
 * Inserção no início — O(1)
 * ────────────────────────────────────────────────────────────── */
Descritor inserirInicio(Descritor d, int chave) {
    Lista *novo = novoNo(chave);

    if (d.prim == NULL) {
        /* Lista estava vazia: novo é o único nó */
        d.prim = novo;
        d.ult  = novo;
    } else {
        novo->prox    = d.prim;  /* novo aponta para o antigo primeiro */
        d.prim->ant   = novo;    /* antigo primeiro aponta de volta para novo */
        d.prim        = novo;    /* descritor atualiza o início */
    }

    d.n++;
    return d;
}

/* ──────────────────────────────────────────────────────────────
 * Inserção no final — O(1) graças ao descritor (campo ult)
 * ────────────────────────────────────────────────────────────── */
Descritor inserirFinal(Descritor d, int chave) {
    Lista *novo = novoNo(chave);

    if (d.ult == NULL) {
        /* Lista estava vazia */
        d.prim = novo;
        d.ult  = novo;
    } else {
        novo->ant  = d.ult;   /* novo aponta de volta para o antigo último */
        d.ult->prox = novo;   /* antigo último encadeia para novo */
        d.ult       = novo;   /* descritor atualiza o fim */
    }

    d.n++;
    return d;
}

/* ──────────────────────────────────────────────────────────────
 * Inserção após um nó específico — O(1)
 * Insere 'novo' imediatamente depois do nó 'p'.
 * ────────────────────────────────────────────────────────────── */
Descritor inserirDepois(Descritor d, Lista *p, int chave) {
    if (p == NULL) {
        printf("Erro: no de referencia invalido.\n");
        return d;
    }

    /* Se p é o último nó, delega para inserirFinal */
    if (p == d.ult) return inserirFinal(d, chave);

    Lista *novo   = novoNo(chave);
    novo->prox    = p->prox;   /* novo aponta para o sucessor de p */
    novo->ant     = p;         /* novo aponta de volta para p */
    p->prox->ant  = novo;      /* o antigo sucessor de p aponta de volta para novo */
    p->prox       = novo;      /* p agora aponta para novo */

    d.n++;
    return d;
}

/* ──────────────────────────────────────────────────────────────
 * Remoção por ponteiro — O(1)
 * Principal vantagem da lista dupla: não precisa percorrer
 * desde o início para encontrar o predecessor.
 * ────────────────────────────────────────────────────────────── */
Descritor removerNo(Descritor d, Lista *p) {
    if (p == NULL) {
        printf("Erro: ponteiro invalido.\n");
        return d;
    }

    /* Atualiza o vizinho anterior */
    if (p->ant != NULL)
        p->ant->prox = p->prox;  /* predecessor pula por cima de p */
    else
        d.prim = p->prox;        /* p era o primeiro: novo início é o próximo */

    /* Atualiza o vizinho posterior */
    if (p->prox != NULL)
        p->prox->ant = p->ant;   /* sucessor aponta de volta para o anterior de p */
    else
        d.ult = p->ant;          /* p era o último: novo fim é o anterior */

    free(p);
    d.n--;
    return d;
}

/* ──────────────────────────────────────────────────────────────
 * Busca por chave — O(n)
 * Retorna ponteiro para o nó ou NULL se não encontrado.
 * ────────────────────────────────────────────────────────────── */
Lista *buscar(Descritor d, int chaveAlvo) {
    Lista *aux = d.prim;
    while (aux != NULL) {
        if (aux->chave == chaveAlvo) return aux;
        aux = aux->prox;
    }
    return NULL;
}

/* ──────────────────────────────────────────────────────────────
 * Remoção por chave — O(n) busca + O(1) remoção
 * ────────────────────────────────────────────────────────────── */
Descritor removerChave(Descritor d, int chaveAlvo) {
    Lista *p = buscar(d, chaveAlvo);
    if (p == NULL) {
        printf("Erro: chave %d nao encontrada.\n", chaveAlvo);
        return d;
    }
    return removerNo(d, p);
}

/* ──────────────────────────────────────────────────────────────
 * Liberação total — O(n)
 * ────────────────────────────────────────────────────────────── */
Descritor liberar(Descritor d) {
    Lista *aux;
    while (d.prim != NULL) {
        aux    = d.prim->prox;
        free(d.prim);
        d.prim = aux;
    }
    d.ult = NULL;
    d.n   = 0;
    return d;
}

/* ──────────────────────────────────────────────────────────────
 * main — demonstração de todas as operações
 * ────────────────────────────────────────────────────────────── */
int main() {
    Descritor d = inicializar();

    /* ── Inserção no final ── */
    printf("=== Insercao no final ===\n");
    d = inserirFinal(d, 10);
    d = inserirFinal(d, 20);
    d = inserirFinal(d, 30);
    imprimirFrente(d);   /* [ 10 <-> 20 <-> 30 ]  (n = 3) */

    /* ── Inserção no início ── */
    printf("\n=== Insercao no inicio ===\n");
    d = inserirInicio(d, 5);
    imprimirFrente(d);   /* [ 5 <-> 10 <-> 20 <-> 30 ]  (n = 4) */

    /* ── Inserção após um nó específico ── */
    printf("\n=== Insercao depois do no com chave 10 ===\n");
    Lista *ref = buscar(d, 10);
    d = inserirDepois(d, ref, 15);
    imprimirFrente(d);   /* [ 5 <-> 10 <-> 15 <-> 20 <-> 30 ]  (n = 5) */

    /* ── Impressão reversa (só possível com lista dupla) ── */
    printf("\n=== Impressao reversa (prox -> ant) ===\n");
    imprimirTras(d);     /* [ 30 <-> 20 <-> 15 <-> 10 <-> 5 ] */

    /* ── Remoção direta por ponteiro — O(1) ── */
    printf("\n=== Remocao direta por ponteiro (chave 15) ===\n");
    Lista *alvo = buscar(d, 15);
    d = removerNo(d, alvo);
    imprimirFrente(d);   /* [ 5 <-> 10 <-> 20 <-> 30 ]  (n = 4) */

    /* ── Remoção por chave ── */
    printf("\n=== Remocao por chave: inicio (5) ===\n");
    d = removerChave(d, 5);
    imprimirFrente(d);   /* [ 10 <-> 20 <-> 30 ]  (n = 3) */

    printf("\n=== Remocao por chave: fim (30) ===\n");
    d = removerChave(d, 30);
    imprimirFrente(d);   /* [ 10 <-> 20 ]  (n = 2) */

    printf("\n=== Remocao de chave inexistente (99) ===\n");
    d = removerChave(d, 99);

    /* ── Descritor ── */
    printf("\n=== Estado do descritor ===\n");
    printf("prim->chave = %d\n", d.prim->chave);
    printf("ult->chave  = %d\n", d.ult->chave);
    printf("n           = %d\n", d.n);

    /* ── Liberação ── */
    printf("\n=== Liberacao da memoria ===\n");
    d = liberar(d);
    imprimirFrente(d);   /* [ lista vazia ] */

    return 0;
}
