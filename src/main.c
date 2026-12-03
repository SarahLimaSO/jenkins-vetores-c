#include <stdio.h>
#include <stdlib.h>
#include "vetor.h"
#include "operacoes_vet.h"

#define MAX 50

int main() {
    int tam;
    printf("Digite o tamanho dos vetores (valor máximo %d): ", MAX);
    scanf("%d", &tam);

    if (tam <= 0 || tam > MAX) {
        printf("Tamanho invalido!\n");
        return 1;
    }

    int *vetA = cria_vetor_vazio(tam);
    int *vetB = cria_vetor_vazio(tam);

    printf("\nDigite os elementos do vetor A:\n");
    vetA = inicializa_vetor(vetA, tam);

    printf("\nDigite os elementos do vetor B:\n");
    vetB = inicializa_vetor(vetB, tam);

    free(vetA);
    free(vetB);
    return 0;
}