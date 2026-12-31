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
Galho *inserirNaAraucaria(Arvore *araucaria, int valor);
int medirAlturaGalho(Galho *galho);
int obterFatorBalanceamento(Galho *galho);
void rotacionarDireita(Galho **raiz, Galho *pai);
void rotacionarEsquerda(Galho **raiz, Galho *pai);
void rotacionarGalhos(Galho **raiz, Galho *pai, int fatorBalancoPai);
void balancearArvore(Galho **raiz, Galho *galho);
void mostrarAraucariaPreOrder(Galho *galho);
void desmatarAraucaria(Galho *galho);

int main(){
    int opcao, valor, sair = FALSE;
    Galho *novo = NULL;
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
                printf("Digite um valor para inserir na araucária: ");
                scanf("%d", &valor);
                novo = inserirNaAraucaria(araucaria, valor);
                balancearArvore(&(araucaria->raiz), novo);
                printf("raiz valor: %d\n", araucaria->raiz->valor);
                printf("raiz pai: %p\n", araucaria->raiz->pai);
                printf("raiz ender: %p\n", araucaria->raiz);
            break;

            case 2:

            break;

            case 3:
                mostrarAraucariaPreOrder(araucaria->raiz);
            break;

            case 4:

            break;

            case 5:

            break;

            default: printf("Valor inválido.\n");
        }

    }

    desmatarAraucaria(araucaria->raiz);
    free(araucaria);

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

Galho *inserirNaAraucaria(Arvore *araucaria, int valor){
    Galho *novo = malloc(sizeof(Galho));
    if (novo == NULL)
        return NULL;

    novo->valor = valor;
    novo->dir = NULL;
    novo->esq = NULL;

    if (araucaria->raiz == NULL){
        novo->pai = NULL;
        araucaria->raiz = novo;
    }
    else {
        Galho *pai;
        Galho *aux = araucaria->raiz;
        while (aux != NULL){
            pai = aux;
            aux = valor > aux->valor? aux->dir : aux->esq;
        }

        if (valor > pai->valor)
            pai->dir = novo;
        else
            pai->esq = novo;

        novo->pai = pai;
    }

    return novo;
}

Galho *quebrarUmGalho(Arvore *araucaria, int valor){
    if (araucaria->raiz == NULL)
        return NULL;

    Galho **aux = &araucaria->raiz;

    while (*aux != NULL && (*aux)->valor != valor){
        aux = valor > (*aux)->valor? &(*aux)->dir : &(*aux)->esq;
    }
    if (*aux == NULL){
        printf("Valor não encontrado.\n");
        return NULL;
    }

    Galho *removido = *aux;

    if ((*aux)->dir == NULL)
        *aux = (*aux)->esq;
    else if ((*aux)->esq == NULL)
        *aux = (*aux)->dir;
    else {
        Galho **auxSucessor = aux;
        aux = &(*aux)->dir;
        while ((*aux)->esq != NULL){
            aux = &(*aux)->esq;
        }

        Galho *sucessor = *aux;
        Galho *pai = (*aux)->pai;
        *aux = sucessor->dir;
        sucessor->dir = removido->dir;
        sucessor->esq = removido->esq;
        *auxSucessor = sucessor;
    }
    // resolver isso aq, ta errado eu acho
    free(removido);
    return pai;
}

int medirAlturaGalho(Galho *galho){
    if (galho == NULL)
        return 0;

    int dir = medirAlturaGalho(galho->dir);
    int esq = medirAlturaGalho(galho->esq);

    return 1 + (dir > esq? dir : esq);
}

int obterFatorBalanceamento(Galho *galho){

    if (galho == NULL)
        return 0;

    int subArvDir = medirAlturaGalho(galho->dir);
    int subArvEsq = medirAlturaGalho(galho->esq);

    int fatorBalanco = subArvDir - subArvEsq;

    return fatorBalanco;
}

void rotacionarEsquerda(Galho **raiz, Galho *pai){
    Galho *filho = pai->dir;

    pai->dir = filho->esq;
    filho->esq = pai;

    if (pai->dir != NULL)
        (pai->dir)->pai = pai;

    if (pai->pai != NULL){
        if (pai->valor > (pai->pai)->valor)
            (pai->pai)->dir = filho;
        else
            (pai->pai)->esq = filho;
    }

    filho->pai = pai->pai;
    pai->pai = filho;

    if (pai == *raiz)
        *raiz = filho;
}

void rotacionarDireita(Galho **raiz, Galho *pai){
    Galho *filho = pai->esq;

    pai->esq = filho->dir;
    filho->dir = pai;

    if (pai->esq != NULL)
        (pai->esq)->pai = pai;

    if (pai->pai != NULL){
        if (pai->valor > (pai->pai)->valor)
            (pai->pai)->dir = filho;
        else
            (pai->pai)->esq = filho;
    }

    filho->pai = pai->pai;
    pai->pai = filho;

    if (pai == *raiz)
        *raiz = filho;
}

void rotacionarGalhos(Galho **raiz, Galho *pai, int fatorBalancoPai){
    int fatorBalancoFilho;

    if (fatorBalancoPai > 0){
        fatorBalancoFilho = obterFatorBalanceamento(pai->dir);
        if (fatorBalancoFilho < 0)
            rotacionarDireita(raiz, pai->dir);

        rotacionarEsquerda(raiz, pai);
    }
    else {
        fatorBalancoFilho = obterFatorBalanceamento(pai->esq);
        if (fatorBalancoFilho > 0)
            rotacionarEsquerda(raiz, pai->esq);

        rotacionarDireita(raiz, pai);
    }
}

void balancearArvore(Galho **raiz, Galho *galho){ // recebe galho recem operado
    if (galho == NULL)
        return;

    int fatorBalanco;

    while (galho != NULL) {
        fatorBalanco = obterFatorBalanceamento(galho);
        if (abs(fatorBalanco) >= 2)
            rotacionarGalhos(raiz, galho, fatorBalanco);

        galho = galho->pai;
    }
}

void mostrarAraucariaPreOrder(Galho *galho){

    if (galho == NULL)
        return;

    printf("\n%d:\n", galho->valor);
    if (galho->esq)
        printf("esq: %d\n", galho->esq->valor);
    else
        printf("esq: NULL\n");

    if (galho->dir)
        printf("dir: %d\n", galho->dir->valor);
    else
        printf("dir: NULL\n");

    if (galho->pai)
        printf("pai: %d\n", galho->pai->valor);
    else
        printf("pai: NULL\n");

    mostrarAraucariaPreOrder(galho->esq);

    mostrarAraucariaPreOrder(galho->dir);
}

void desmatarAraucaria(Galho *galho){
    if (galho == NULL)
        return;

    desmatarAraucaria(galho->esq);

    desmatarAraucaria(galho->dir);

    free(galho);
}
