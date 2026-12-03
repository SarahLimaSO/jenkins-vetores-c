#include <stdio.h>
#include <stdlib.h>
#include "vetor.h"
#include "operacoes_vet.h"

#define MAX 50

int main() {
    int tam;
    printf("Digite o tamanho dos vetores (valor máximo %d):\n", MAX);
    scanf("%d", &tam);

    if (tam <= 0 || tam > MAX) {
        printf("Tamanho invalido!\n");
        return 1;
    }

    int *vetA = cria_vetor_vazio(tam);
    int *vetB = cria_vetor_vazio(tam);

    printf("Digite os elementos do vetor A:\n");
    vetA = inicializa_vetor(vetA, tam);

    printf("Digite os elementos do vetor B:\n");
    vetB = inicializa_vetor(vetB, tam);

    int *result = soma_vet(vetA, vetB, tam);
    
    printf("Soma: ");
    for(int i = 0; i < tam; i++){
        printf("%d ", result[i]);
    }
    printf("\n");

    result = subtracao_vet(vetA, vetB, tam);

    printf("Subtração: ");
    for(int i = 0; i < tam; i++){
        printf("%d ", result[i]);
    }
    printf("\n");

    free(vetA);
    free(vetB);
    free(result);
    return 0;
}