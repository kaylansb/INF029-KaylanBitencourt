#include <stdio.h>
#include <stdlib.h>

#define ESQUERDA 0
#define DIREITA 1
#define TRUE 1
#define FALSE 0

typedef struct galho {
    int valor;
    struct galho *esq, *dir;
} Galho;

typedef struct arvore {
    Galho *raiz;
} Arvore;

void exibirMenu();
void inserirGalho(Arvore *jatoba, int valor);
void quebrarUmGalho(Arvore *jatoba, int valor);
Galho *procurarSubstitutoDoRemovido(Galho *substituto, int flag);
void mostrarJatobaPreOrder(Galho *galho);
void mostrarJatobaInOrder(Galho *galho);
void mostrarJatobaPosOrder(Galho *galho);
void desmatarArvore(Galho *galho);

int main(){
    int opcao, valor, sair = FALSE;
    Arvore *jatoba = malloc(sizeof(Arvore));
    if (jatoba == NULL)
        return -1;

    jatoba->raiz = NULL;

    while (!sair){
        exibirMenu();
        scanf("%d", &opcao);

        switch (opcao) {
            case 0: sair = TRUE;
            break;

            case 1:
                printf("Digite um valor para inserir: ");
                scanf("%d", &valor);
                inserirGalho(jatoba, valor);
            break;

            case 2:
                printf("Digite um valor para remover: ");
                scanf("%d", &valor);
                quebrarUmGalho(jatoba, valor);
            break;

            case 3:
                mostrarJatobaPreOrder(jatoba->raiz);
                printf("\n");
            break;

            case 4:
                mostrarJatobaInOrder(jatoba->raiz);
                printf("\n");
            break;

            case 5:
                mostrarJatobaPosOrder(jatoba->raiz);
                printf("\n");
            break;

            default: printf("Valor inválido.\n");
        }

        mostrarJatobaPreOrder(jatoba->raiz);
        printf("\n");
    }

    desmatarArvore(jatoba->raiz);
    free(jatoba);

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
        printf("Árvore sem raiz.\n");
        return;
    }

    Galho *removido = jatoba->raiz;
    Galho *aux = jatoba->raiz;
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

    if (removido->dir != NULL)
        aux = procurarSubstitutoDoRemovido(removido, ESQUERDA);
    else if (removido->esq != NULL)
        aux = procurarSubstitutoDoRemovido(removido, DIREITA);
    else
        aux = NULL;

    if (jatoba->raiz == removido)
        jatoba->raiz = aux;
    else if (removido->valor > pai->valor)
        pai->dir = aux;
    else
        pai->esq = aux;

    if (aux != NULL){
        aux->dir = removido->dir;
        aux->esq = removido->esq;
    }

    free(removido);
}

Galho *procurarSubstitutoDoRemovido(Galho *paiDoSubstituto, int flag){
    Galho *substituto;

    if (flag == ESQUERDA){
        substituto = paiDoSubstituto->dir;
        while (substituto->esq){
            paiDoSubstituto = substituto;
            substituto = substituto->esq;
        }
        if (paiDoSubstituto->dir == substituto)
            paiDoSubstituto->dir = substituto->dir;
        else
            paiDoSubstituto->esq = substituto->dir;
    }

    else {
        substituto = paiDoSubstituto->esq;
        while (substituto->dir){
            paiDoSubstituto = substituto;
            substituto = substituto->dir;
        }
        if (paiDoSubstituto->esq == substituto)
            paiDoSubstituto->esq = substituto->esq;
        else
            paiDoSubstituto->dir = substituto->esq;
    }

    return substituto;
}

void mostrarJatobaPreOrder(Galho *galho){
    if (galho == NULL)
        return;

    printf("%d\t", galho->valor);

    mostrarJatobaPreOrder(galho->esq);

    mostrarJatobaPreOrder(galho->dir);
}

void mostrarJatobaInOrder(Galho *galho){
    if (galho == NULL)
        return;

    mostrarJatobaInOrder(galho->esq);

    printf("%d\t", galho->valor);

    mostrarJatobaInOrder(galho->dir);
}

void mostrarJatobaPosOrder(Galho *galho){
    if (galho == NULL)
        return;

    mostrarJatobaPosOrder(galho->esq);

    mostrarJatobaPosOrder(galho->dir);

    printf("%d\t", galho->valor);
}

void desmatarArvore(Galho *galho){ // (pos order)
    if (galho == NULL)
        return;

    desmatarArvore(galho->esq);

    desmatarArvore(galho->dir);

    free(galho);
}




// função de remover muito mais bonita e meio confusa
// mas muito legal e bonita, mas confusa:

// void quebrarUmGalho(Arvore *jatoba, int valor){
//     Galho **p = &jatoba->raiz;
//     while (*p != NULL && (*p)->valor != valor)
//         p = (valor > (*p)->valor) ? &(*p)->dir : &(*p)->esq;
//
//     if (*p == NULL){
//         printf("Valor não encontrado.\n");
//         return;
//     }
//
//     Galho *removido = *p;
//
//     if (removido->esq == NULL)            // só precisa de busca ao substituto
//         *p = removido->dir;               // quando o nó a ser removido tem
//     else if (removido->dir == NULL)       // 2 filhos, possuindo 1 ou nenhum
//         *p = removido->esq;               // não é necessário
//     else {
//         Galho **q = &removido->dir;
//         while ((*q)->esq != NULL)
//             q = &(*q)->esq;
//
//         Galho *sucessor = *q;
//         *q = sucessor->dir;               // *q == pai->esq == sucessor
//         sucessor->esq = removido->esq;    // ou seja, eu posso mudar o
//         sucessor->dir = removido->dir;    // pai->esq só com a variavel q
//         *p = sucessor;
//     }
//
//     free(removido);
// }
''
