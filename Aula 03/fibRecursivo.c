#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int fibR(int n){
    if (n <= 0){
        return 0;
    }
    else if (n==1){
        return 1;
    }
    else 
        return fibR(n-1) + fibR(n-2);
}

int fibI(int n){
    int i, k, F;
    i = 1;
    F = 0;

    for (k=1; k<=n; k++){
        F += i;
        i = F - i;
    }

    return F;
}

int main(){
    int n;
    int resultadoRec, resultadoInt;
    clock_t inicio, fim;
    double tempoRec, tempoInt;

    n = 35;

    inicio = clock();
    resultadoRec = fibR(n);
    fim = clock();
    tempoRec = (double)(fim - inicio) / CLOCKS_PER_SEC;

    inicio = clock();
    resultadoInt = fibI(n);
    fim = clock();
    tempoInt = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("Fiboncci Recursivo %d Resultado: %d - Tempo: %d\n", n, resultadoRec, tempoRec);
    printf("Fiboncci Iteradivo %d Resultado: %d - Tempo: %d", n, resultadoInt, tempoInt);

    return 0;

}