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
void inserirNoInicio(amarras **lista, int valor);
void inserirNoMeio(amarras **lista, int valor, int valorRef);
void inserirNoFim(amarras **lista, int valor);
void removerNoInicio(amarras **lista);
void removerDoMeio(amarras **lista, int valorRef);
void removerDoFim(amarras **lista);
void imprimirAmarras(amarras *lista);
void iWantToBreakFree(amarras **lista);

int main(){
    printf("aqui conterá listas encadeadas sem pé nem cabeça, sem cabeça nem pé (duplamente)!\n");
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
    if (*lista == NULL){
        novo->prox = novo;
        novo->anterior = novo;
        *lista = novo;
    }
    else {
        novo->prox = *lista;
        novo->anterior = (*lista)->anterior;
        (*lista)->anterior->prox = novo;
        (*lista)->anterior = novo;
        *lista = novo;
    }

}

void inserirNoMeio(amarras **lista, int valor, int valorRef){
    if (*lista == NULL)
        return;

    amarras *aux = *lista;
    while (aux != (*lista)->anterior && aux->valor != valorRef){
        aux = aux->prox;
    }

    if (aux->valor == valorRef){
        amarras *novo = malloc(sizeof(amarras));
        if (novo == NULL)
            return;

        novo->valor = valor;
        novo->prox = aux->prox;
        novo->anterior = aux;
        aux->prox->anterior = novo;
        aux->prox = novo;
    }
}

void inserirNoFim(amarras **lista, int valor){
    amarras *novo = malloc(sizeof(amarras));
    if (novo == NULL)
        return;

    novo->valor = valor;
    if (*lista == NULL){
        novo->prox = novo;
        novo->anterior = novo;
        *lista = novo;
    }
    else {
        novo->prox = *lista;
        novo->anterior = (*lista)->anterior;
        (*lista)->anterior->prox = novo;
        (*lista)->anterior = novo;
    }
}

void removerNoInicio(amarras **lista){
    if (*lista == NULL)
        return;

    amarras *aux = *lista;
    if ((*lista)->prox == *lista)
        *lista = NULL;

    else {
        (*lista)->anterior->prox = (*lista)->prox;
        (*lista)->prox->anterior = (*lista)->anterior;
        *lista = (*lista)->prox;
    }

    free(aux);
}

void removerDoMeio(amarras **lista, int valorRef){
    if (*lista == NULL)
        return;

    if ((*lista)->valor == valorRef)
        removerNoInicio(lista);
    else {
        amarras *aux = (*lista)->prox;
        while (aux != *lista && aux->valor != valorRef){
            aux = aux->prox;
        }

        if (aux->valor == valorRef){
            aux->anterior->prox = aux->prox;
            aux->prox->anterior = aux->anterior;
            free(aux);
        }
    }

}

void removerDoFim(amarras **lista){
    if (*lista == NULL)
        return;

    amarras *aux = *lista;
    if ((*lista)->prox == *lista)
        *lista = NULL;
    else {
        aux = aux->anterior;
        aux->anterior->prox = aux->prox;
        aux->prox->anterior = aux->anterior;
    }

    free(aux);
}

void imprimirAmarras(amarras *lista){
    if (lista == NULL)
        return;

    amarras *inicio = lista;
    printf("\nA Lista: ");
    do {
        printf("%d\t", lista->valor);
        lista = lista->prox;
    }
    while (lista != inicio);

    printf("\n");
}

void iWantToBreakFree(amarras **lista){
    if (*lista == NULL)
        return;

    amarras *aux;
    (*lista)->anterior->prox = NULL;

    while (*lista){
        aux = *lista;
        *lista = (*lista)->prox;
        free(aux);
    }
}
