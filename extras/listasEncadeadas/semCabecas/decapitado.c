#include <stdio.h>
#include <stdlib.h>
#define TRUE 1
#define FALSE 0

typedef struct lacos {
    int valor;
    struct lacos *prox;
} amarras;

void exibirMenu();
void inserirNoInicio(amarras **lista, int valor);
void inserirNoMeio(amarras **lista, int valor, int valorRef);
void inserirNoFim(amarras **lista, int valor);
void removerNoInicio(amarras **lista);
void removerDoMeio(amarras **lista, int valorRef);
void removerDoFim(amarras **lista);
void imprimirAmarras(amarras *lista);
void iWantToBreakFree(amarras **lista);

int main(){
    printf("aqui conterá listas encadeadas sem pé nem cabeça!\n");
    amarras *lista = NULL;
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
                inserirNoInicio(&lista, valor);
            break;

            case 2:
                printf("Digite um valor para inserir na lista e um valor de referência: ");
                scanf("%d %d", &valor, &valorRef);
                inserirNoMeio(&lista, valor, valorRef);
            break;

            case 3:
                printf("Digite um valor para inserir na lista: ");
                scanf("%d", &valor);
                inserirNoFim(&lista, valor);
            break;

            case 4:
                removerNoInicio(&lista);
            break;

            case 5:
                printf("Digite um valor para ser removido: ");
                scanf("%d", &valorRef);
                removerDoMeio(&lista, valorRef);
            break;

            case 6:
                removerDoFim(&lista);
            break;

            default: printf("Opção Inválida!\n");

        }
        imprimirAmarras(lista);
    }

    iWantToBreakFree(&lista);

    return 0;
}

void exibirMenu(){
    printf("---------------------------\n");
    printf("0. Sair\n");
    printf("1. Inserir no inicio\n");
    printf("2. Inserir no meio\n");
    printf("3. Inserir no final\n");
    printf("4. Remover do inicio\n");
    printf("5. Remover do  meio\n");
    printf("6. Remover do final\n");
    printf("---------------------------\n");
    printf("Digite sua escolha: ");
}

void inserirNoInicio(amarras **lista, int valor){
    amarras *novo = malloc(sizeof(amarras));
    if (novo == NULL)
        return;

    novo->valor = valor;
    novo->prox = *lista;
    *lista = novo;
}

void inserirNoMeio(amarras **lista, int valor, int valorRef){

    amarras *aux = *lista;
    while (aux != NULL && aux->valor != valorRef){
        aux = aux->prox;
    }

    if (aux != NULL){
        amarras *novo = malloc(sizeof(amarras));
        if (novo == NULL)
            return;

        novo->valor = valor;
        novo->prox = aux->prox;
        aux->prox = novo;
    }
}

void inserirNoFim(amarras **lista, int valor){
    amarras *novo = malloc(sizeof(amarras));
    if (novo == NULL)
        return;

    novo->valor = valor;
    if (*lista == NULL)
        *lista = novo;

    else {
        amarras *aux = *lista;
        while (aux->prox != NULL){
            aux = aux->prox;
        }

        aux->prox = novo;
    }
    novo->prox = NULL;
}

void removerNoInicio(amarras **lista){
    if (*lista == NULL)
        return;

    amarras *aux = *lista;
    if ((*lista)->prox != NULL)
        *lista = (*lista)->prox;
    else
        *lista = NULL;

    free(aux);
}

void removerDoMeio(amarras **lista, int valorRef){
    if (*lista == NULL)
        return;

    amarras *aux = *lista;
    if ((*lista)->valor == valorRef){
        *lista = (*lista)->prox;
        free(aux);
    }
    else {
        while (aux->prox != NULL && aux->prox->valor != valorRef){
            aux = aux->prox;
        }

        if (aux->prox != NULL){
            amarras *noRemovido = aux->prox;
            aux->prox = noRemovido->prox;
            free(noRemovido);
        }
    }
}

void removerDoFim(amarras **lista){
    if (*lista == NULL)
        return;

    amarras *aux = *lista;
    if ((*lista)->prox == NULL){
        *lista = NULL;
        free(aux);
    }
    else {
        amarras *noRemovido = aux->prox;
        while (noRemovido->prox != NULL){
            noRemovido = noRemovido->prox;
            aux = aux->prox;
        }

        aux->prox = NULL;
        free(noRemovido);
    }
}

void imprimirAmarras(amarras *lista){

    printf("\nA Lista: ");
    while (lista){
        printf("%d\t", lista->valor);
        lista = lista->prox;
    }
    printf("\n");
}

void iWantToBreakFree(amarras **lista){
    amarras *aux;

    while (*lista){
        aux = *lista;
        *lista = (*lista)->prox;
        free(aux);
    }
}
