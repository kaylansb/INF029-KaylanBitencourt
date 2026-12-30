#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

#define abs(x) ((x) < 0? (x)*-1 : (x))

typedef struct galho {
    int valor;
    struct galho *esq, *dir, *pai;
} Galho;

typedef struct arvore {
    struct galho *raiz;
} Arvore;

void exibirMenu();

int main(){
    int opcao, valor, sair = FALSE;
    Arvore *araucaria = malloc(sizeof(Arvore));
    if (araucaria == NULL)
        return -1;

    araucaria->raiz = NULL;

    while (!sair){
        exibirMenu();
        scanf("%d", &opcao);

        switch (opcao) {
            case 0: sair = TRUE;
            break;

            case 1:

            break;

            case 2:

            break;

            case 3:

            break;

            case 4:

            break;

            case 5:

            break;

            default: printf("Valor inválido.\n");
        }

    }


    return 0;
}

void exibirMenu(){
    printf("0. sair\n");
    printf("1. inserir\n");
    printf("2. remover\n");
    printf("3. imprimir pre order\n");
    printf("4. imprimir in order\n");
    printf("5. imprimir pos order\n");
    printf("Digite uma opção: ");
}

int medirAlturaGalho(Galho *galho){
    if (galho == NULL)
        return 0;

    int dir = medirAlturaGalho(galho->dir);
    int esq = medirAlturaGalho(galho->esq);

    return 1 + dir > esq? dir : esq;
}

int obterFatorBalanceamento(Galho *galho){

    if (galho == NULL)
        return 0;

    int subArvDir = medirAlturaGalho(galho->dir);
    int subArvEsq = medirAlturaGalho(galho->esq);

    int fatorBalanco = subArvDir - subArvEsq;

    return fatorBalanco;
    // if (abs(fatorBalanco) >= 2)
    //     balancearArvore(galho, fatorBalanco);

    // fb(galho->pai);
}

void rotacionarGalhos(Galho *galho, int fatorBalanco){

}

void balancearArvore(Galho *galho){ // recebe galho recem operado
    if (galho == NULL)
        return;

    int fatorBalanco;

    while (galho != NULL){
        fatorBalanco = obterFatorBalanceamento(galho);
        if (abs(fatorBalanco) >= 2)
            rotacionarGalhos(galho, fatorBalanco);

        galho = galho->pai;
    }
}
