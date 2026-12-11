#include <stdio.h>
#include <stdlib.h>
#define TRUE 1
#define FALSE 0

typedef struct lacos {
    int valor;
    struct lacos *prox;
    struct lacos *anterior;
} amarras;

void exibirMenu();
void inserirNoInicio(amarras *cabeca, int valor);
void inserirNoMeio(amarras *cabeca, int valor, int anteriorRef);
void inserirNoFim(amarras *cabeca, int valor);
void removerNoInicio(amarras *cabeca);
void removerDoMeio(amarras *cabeca, int valorRef);
void removerDoFim(amarras *cabeca);
void imprimirAmarras(amarras *cabeca);
void iWantToBreakFree(amarras **lista);

int main(){
    amarras *cabeca = malloc(sizeof(amarras));
    if (cabeca == NULL)
        return 1;
    cabeca->prox = cabeca;
    cabeca->anterior = cabeca;

    int opcao, valor, valorRef, sair = FALSE;

    while (!sair){
        exibirMenu();
        scanf("%d", &opcao);
    
        switch (opcao){
            case 0: 
                sair = TRUE;
            break;
            
            case 1:
                printf("Digite um valor para inserir na lista: ");
                scanf("%d", &valor);
                inserirNoInicio(cabeca, valor);
            break;

            case 2:
                printf("Digite um valor para inserir na lista e um valor de referencia: ");
                scanf("%d %d", &valor, &valorRef);
                inserirNoMeio(cabeca, valor, valorRef);
            break;

            case 3:
                printf("Digite um valor para inserir na lista: ");
                scanf("%d", &valor);
                inserirNoFim(cabeca, valor);                
            break;

            case 4: 
                removerNoInicio(cabeca);
            break;

            case 5: 
                printf("Digite um valor a ser removido: ");
                scanf("%d", &valorRef);
                removerDoMeio(cabeca, valorRef);
            break;

            case 6: 
                removerDoFim(cabeca);
            break;

            default: printf("Valor invalido.\n");
        }

        imprimirAmarras(cabeca);
    }


    iWantToBreakFree(&cabeca);

    return 0;
}

void exibirMenu(){
    printf("---------------------------\n");
    printf("0. Sair\n");
    printf("1. Inserir no inicio\n");
    printf("2. Inserir no meio\n");
    printf("3. Inserir no final\n");
    printf("4. Remover do inicio\n");
    printf("5. Remover do meio\n");
    printf("6. Remover do final\n");
    printf("---------------------------\n");
    printf("Digite sua escolha: ");
}

void imprimirAmarras(amarras *cabeca){

    printf("\nA Lista: ");
    amarras *aux = cabeca->prox;
    while (aux != cabeca){
        printf("%d\t", aux->valor);
        aux = aux->prox;
    }
    printf("\n");
}

void iWantToBreakFree(amarras **lista){
    amarras *aux;
    (*lista)->anterior->prox = NULL;

    while (*lista){
        aux = *lista;
        *lista = (*lista)->prox;
        free(aux);
    }
}
