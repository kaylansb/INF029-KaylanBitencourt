#include <stdio.h>

int somarVetor(int vet[], int tam){
    if (tam == 0)
        return 0;

    return somarVetor(vet, tam - 1) + vet[tam - 1];
}

// tam: 0    return 0
// tam: 1    somarVetor(tam=0) + vet[tam - 1]
// tam: 2    somarVetor(tam=1) + vet[tam - 1]
// tam: 3    somarVetor(tam=2) + vet[tam - 1]

int main(){
    int vet[] = {0, 1, -1, 2, -3, 5};

    printf("result: %d\n", somarVetor(vet, 6));

    return 0;
}
