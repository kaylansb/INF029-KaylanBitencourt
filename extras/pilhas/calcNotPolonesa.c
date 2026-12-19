#include <stdio.h>
#include <stdlib.h>

enum {OOM = -5, STACK_UNDERFLOW, ERRO_EXPRESSAO, SUCESSO};

typedef struct Elemento{
    float valor;
    struct Elemento *abaixo;
} elemento;

typedef struct Pilha {
    struct Elemento *topo;
} pilha;

int empilhar(pilha *expressao, float valor);
float desempilhar(pilha *expressao);
float realizarOperacao(float numA, float numB, char operador);
void mostrarExpressao(pilha *expressao);
void iWantToBreakFree(pilha **expressao);

int main(){
    float numA, numB, resultado;
    int ch, relatorio;
    pilha *expressao = malloc(sizeof(pilha));
    if (expressao == NULL){
        printf("Erro por falta de memória.\n");
        return OOM;
    }
    expressao->topo = NULL;

    printf("Digite sua expressão na notação polonesa reversa:\n");
    while ((ch = getchar()) != '\n'){
        if (ch >= '0' && ch <= '9'){
            ch -= '0';
            relatorio = empilhar(expressao, ch);
            if (relatorio == OOM){
                printf("Erro por falta de memória.\n");
                iWantToBreakFree(&expressao);
                return OOM;
            }
        }

        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/'){
            if  (expressao->topo == NULL || expressao->topo->abaixo == NULL){
                printf("Erro! Stack underflow.\n");
                iWantToBreakFree(&expressao);
                return STACK_UNDERFLOW;
            }
            numB = desempilhar(expressao);
            numA = desempilhar(expressao);
            resultado = realizarOperacao(numA, numB, ch);

            relatorio = empilhar(expressao, resultado);
            if (relatorio == OOM){
                printf("Erro por falta de memória.\n");
                iWantToBreakFree(&expressao);
                return OOM;
            }
        }
    }

    mostrarExpressao(expressao);

    if (expressao->topo != NULL && expressao->topo->abaixo == NULL)
        printf("Resultado: %.1f\n", expressao->topo->valor);
    else
        printf("Erro na expressão.\n");

    iWantToBreakFree(&expressao);

    return 0;
}

int empilhar(pilha *expressao, float valor){
    elemento *novo = malloc(sizeof(elemento));
    if (novo == NULL)
        return OOM;

    novo->valor = valor;
    novo->abaixo = expressao->topo;
    expressao->topo = novo;

    return SUCESSO;
}

float desempilhar(pilha *expressao){

    float valor = expressao->topo->valor;
    elemento *aux = expressao->topo;
    expressao->topo = expressao->topo->abaixo;
    free(aux);

    return valor;
}

float realizarOperacao(float numA, float numB, char operador){

    switch (operador){
        case '+':
            return numA + numB;

        case '-':
            return numA - numB;

        case '*':
            return  numA * numB;

        case '/':
            return numA / numB;

    }
}

void mostrarExpressao(pilha *expressao){
    elemento *aux = expressao->topo;

    while (aux != NULL){
        printf("%.1f\t", aux->valor);
        aux = aux->abaixo;
    }
    printf("\n");
}

void iWantToBreakFree(pilha **expressao){
    elemento *aux;

    while((*expressao)->topo != NULL){
        aux = (*expressao)->topo;
        (*expressao)->topo = (*expressao)->topo->abaixo;
        free(aux);
    }
    free(*expressao);
}
