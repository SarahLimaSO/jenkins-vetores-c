#include <stdlib.h>
#include "operacoes_vet.h"

int *soma_vet(int* vetA, int *vetB, int tam){
    int* result = calloc(sizeof(int), tam);

    for (int i = 0; i < tam; i++) {
        result[i] = vetA[i] + vetB[i];
    }
    return result;
}

int *subtracao_vet(int* vetA, int *vetB, int tam){
    int* result = calloc(sizeof(int), tam);

    for (int i = 0; i < tam; i++) {
        result[i] = vetA[i] - vetB[i];
    }
    return result;
}