#include <stdio.h>
#include <stdlib.h>
#define TAM 10
#define TRUE 1
#define FALSE 0
#define INTERVALO_ATENDIMENTO 3

typedef struct Fila {
    char **nome;
    int inicio;
    int fim;
    int qtdElementos;
} fila;

void colocarNaFila(fila *fila);
void atenderCidadao(fila *fila);
void imprimirFila(fila *fila);
void iWantToBreakFree(fila *fila);

int main(){
    int opcao, contador = 0, sair = FALSE;
    fila *priorizando = calloc(1, sizeof(fila));
    if (priorizando == NULL){
        printf("Erro ao alocar memória.\n");
        return -1;
    }

    priorizando->nome = malloc(TAM*sizeof(char*));
    if (priorizando->nome == NULL){
        printf("Erro ao alocar memória.\n");
        return -1;
    }


    fila *atoa = calloc(1, sizeof(fila));
    if (atoa == NULL){
        printf("Erro ao alocar memória.\n");
        return -1;
    }

    atoa->nome = malloc(TAM*sizeof(char*));
    if (atoa->nome == NULL){
        printf("Erro ao alocar memória.\n");
        return -1;
    }


    while (!sair){
        printf("Digite uma opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao){
            case 0:
                sair = TRUE;
                break;

            case 1:
                colocarNaFila(priorizando);
                break;

            case 2:
                colocarNaFila(atoa);
            break;

            case 3:
                if (contador < INTERVALO_ATENDIMENTO && priorizando->qtdElementos > 0){
                    atenderCidadao(priorizando);
                    contador++;
                }
                else {
                    atenderCidadao(atoa);
                    contador = 0;
                }
            break;

            default: printf("Opção inválida!\n");
        }

        printf("Fila Prioridade:\n");
        imprimirFila(priorizando);

        printf("Fila atoa:\n");
        imprimirFila(atoa);
    }

    printf("Fila Prioridade:\n");
    imprimirFila(priorizando);

    printf("Fila atoa:\n");
    imprimirFila(atoa);

    iWantToBreakFree(priorizando);
    iWantToBreakFree(atoa);

    free(priorizando);
    free(atoa);

    return 0;
}

void colocarNaFila(fila *fila){
    if (fila->qtdElementos == TAM){
        printf("Fila Cheia!\n");
        return;
    }

    fila->nome[fila->fim] = malloc(20*sizeof(char));
    if (fila->nome[fila->fim] == NULL){
        printf("Erro ao alocar memória\n");
        return;
    }

    printf("Digite o nome para entrar na fila:\n");
    fgets(fila->nome[fila->fim], 20, stdin);

    fila->fim = (fila->fim + 1) % TAM;
    fila->qtdElementos++;
}

void atenderCidadao(fila *fila){
    if (fila->qtdElementos == 0){
        printf("Fila Vazia!\n");
        return;
    }

    free(fila->nome[fila->inicio]);
    fila->inicio = (fila->inicio + 1) % TAM;
    fila->qtdElementos--;
}

void imprimirFila(fila *fila){
    int i, j;

    for (i = 0, j = fila->inicio; i < fila->qtdElementos; i++, j = (j + 1) % TAM)
        printf("%s", fila->nome[j]);

    printf("\n");

}

void iWantToBreakFree(fila *fila){
    int i, j;

    for (i = 0, j = fila->inicio; i < fila->qtdElementos; i++, j = (j + 1) % TAM)
        free(fila->nome[j]);

    free(fila->nome);

}
