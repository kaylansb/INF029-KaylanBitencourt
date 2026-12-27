#include <stdio.h>
#include <stdlib.h>

#define ESQUERDA 0
#define DIREITA 1

typedef struct galho {
    int valor;
    struct galho *esq, *dir;
} Galho;

typedef struct arvore {
    Galho *raiz;
} Arvore;

void inserirGalho(Arvore *jatoba, int valor);
void quebrarUmGalho(Arvore *jatoba, int valor);
Galho *procurarSubstitutoDoRemovido(Galho *substituto, int flag);

int main(){
    Arvore *jatoba = malloc(sizeof(Arvore));
    if (jatoba == NULL)
        return -1;

    jatoba->raiz = NULL;




    return 0;
}

void inserirGalho(Arvore *jatoba, int valor){
    Galho *novo = malloc(sizeof(Galho));
    if (novo == NULL){
        printf("Não foi possível colocar galho na árvore! Galho defeituoso.\n");
        return;
    }

    novo->valor = valor;
    novo->dir = NULL;
    novo->esq = NULL;

    if (jatoba->raiz == NULL)
        jatoba->raiz = novo;
    else {
        Galho *pai;
        Galho *aux = jatoba->raiz;

        while (aux != NULL){
            pai = aux;

            if (valor > aux->valor)
                aux = aux->dir;
            else
                aux = aux->esq;
        }

        if (valor > pai->valor)
            pai->dir = novo;
        else
            pai->esq = novo;
    }
}

void quebrarUmGalho(Arvore *jatoba, int valor){
    if (jatoba->raiz == NULL){
        printf("Sem galhos para remover.\n");
        return;
    }

    Galho *removido, *aux = jatoba->raiz;
    Galho *pai = jatoba->raiz;

    while (aux != NULL && aux->valor != valor){
        pai = aux;

        if (valor > aux->valor)
            aux = aux->dir;
        else
            aux = aux->esq;
    }
    if (aux == NULL){
        printf("Valor não encontrado.\n");
        return;
    }

    removido = aux;

    if (aux->esq == NULL)
        aux = procurarSubstitutoDoRemovido(aux->dir, ESQUERDA);
    else
        aux = procurarSubstitutoDoRemovido(aux->esq, DIREITA);

    if (removido == jatoba->raiz)
        jatoba->raiz = aux;

    else if (removido->dir == NULL && removido->esq == NULL){
        if (removido->valor > pai->valor)
            pai->dir = NULL;
        else
            pai->esq = NULL;
    }

    free(removido);
}

Galho *procurarSubstitutoDoRemovido(Galho *substituto, int flag){
    if (substituto == NULL)
        return NULL;

    Galho *paiDoSubstituto = substituto;

    if (flag == ESQUERDA){
        while (substituto->esq){
            paiDoSubstituto = substituto;
            substituto = substituto->esq;
        }
        if (substituto != paiDoSubstituto){
            if (substituto->dir)
                paiDoSubstituto->esq = substituto->dir;
            else
                paiDoSubstituto->esq = NULL;
        }
    }

    else {
        while (substituto->dir){
            paiDoSubstituto = substituto;
            substituto = substituto->dir;
        }
        if (substituto != paiDoSubstituto){
            if (substituto->esq)
                paiDoSubstituto->dir = substituto->esq;
            else
                paiDoSubstituto->dir = NULL;
        }
    }

    return substituto;
}
