#include <stdio.h>
#include <stdlib.h>
#include "vetor.h"

int *cria_vetor_vazio(int tam){
    int *vet = calloc(sizeof(int), tam);
    return vet;
}

int *inicializa_vetor(int* vet, int tam){
    for (int i = 0; i < tam; i++) {
        scanf("%d", &vet[i]);
    }
    return vet;
}