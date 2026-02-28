#include <stdio.h>

struct Lista {
    int chave;
};

int buscaSequencial(struct Lista L[], int n, int x){
    int i = 0;
    while (i <= n-1){
        if (L[i].chave == x){
            return i;
        } else 
            i++;
    }
    return -1;
}

int buscaComSentinela(struct Lista L[], int n, int x){
    int i = 0;
    L[n].chave = x;

    while (L[i].chave != x){
        i++;
    }

    if (i != n){
        return i;
    } else {
        return -1;
    }

}

int main(){
    struct Lista lista[] = {
        {10},
        {20},
        {30},
        {40},
        {50}
    };

    int n = 5;
    int x = 40;

    // int posicao = buscaSequencial(lista, n, x);
    int posicao = buscaComSentinela(lista, n, x);

    if (posicao != -1){
        printf("Elemlento encontrado na posicao %d ", posicao);
    } else {
        printf("Elemento nao encontrado");
    }
}