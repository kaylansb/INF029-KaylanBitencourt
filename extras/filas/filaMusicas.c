#include <stdio.h>
#include <stdlib.h>
#define TRUE 1
#define FALSE 0
#define TAM 10

typedef struct Fila {
    char **musicas;
    int inicio;
    int fim;
    int qtdElementos;
} fila;

void adicionarNaFila(fila *reprodutor);
void reproduzirMusica(fila *reprodutor);
void mostrarFila(fila *reprodutor);
void iWantToBreakFree(fila *reprodutor);

int main(){
    int opcao, sair = FALSE;
    fila *reprodutor = calloc(1, sizeof(fila));
    if (reprodutor == NULL){
        printf("Erro ao alocar memória.\n");
        return -1;
    }

    reprodutor->musicas = malloc(TAM*sizeof(char*));
    if (reprodutor->musicas == NULL){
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
                adicionarNaFila(reprodutor);
            break;

            case 2:
                reproduzirMusica(reprodutor);
            break;

            default: printf("Opção inválida!\n");
        }

        mostrarFila(reprodutor);
    }

    iWantToBreakFree(reprodutor);
    free(reprodutor);

    return 0;
}

void adicionarNaFila(fila *reprodutor){
    if (reprodutor->qtdElementos == TAM){
        printf("Lista cheia!\n");
        return;
    }

    reprodutor->musicas[reprodutor->fim] = malloc(20*sizeof(char));
    if (reprodutor->musicas[reprodutor->fim] == NULL){
        printf("Erro ao alocar memória.\n");
        return;
    }

    printf("Digite a música a ser inserida na fila: ");
    fgets(reprodutor->musicas[reprodutor->fim], 20, stdin);

    reprodutor->fim = (reprodutor->fim + 1) % TAM;
    reprodutor->qtdElementos++;
}

void reproduzirMusica(fila *reprodutor){
    if (reprodutor->qtdElementos == 0){
        printf("Lista vazia!\n");
        return;
    }

    free(reprodutor->musicas[reprodutor->inicio]);
    reprodutor->inicio = (reprodutor->inicio + 1) % TAM;
    reprodutor->qtdElementos--;
}

void mostrarFila(fila *reprodutor){
    int i, j;

    printf("A Fila:\n");
    for (i = 0, j = reprodutor->inicio; i < reprodutor->qtdElementos; i++, j = (j + 1) % TAM)
        printf("%s\n", reprodutor->musicas[j]);

    printf("\n");
}

void iWantToBreakFree(fila *reprodutor){
    int i, j;

    for (i = 0, j = reprodutor->inicio; i < reprodutor->qtdElementos; i++, j = (j + 1) % TAM)
        free(reprodutor->musicas[j]);

    free(reprodutor->musicas);
}
