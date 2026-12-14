#include <stdio.h>
#include <stdlib.h>
#define TRUE 1
#define FALSE 0

typedef struct peca {
    char *nome;
    struct peca *abaixo;
} roupa;

typedef struct {
    struct peca *topo;
} pilhaRoupas;

void exibirMenu();
char *pegarNomeDaRoupa();
void botarNaPilhaDeRoupas(pilhaRoupas *pilha);
void lavarUmaPeca(pilhaRoupas *pilha);
void exibirBagunca(pilhaRoupas *pilha);
void lavarAsRoupas(pilhaRoupas *pilha);

int main(){
    pilhaRoupas *pilha = malloc(sizeof(pilhaRoupas));
    if (pilha == NULL)
        return 1;

    pilha->topo = NULL;
    int opcao, sair = FALSE;

    while (!sair){
        exibirMenu();
        printf("Digite uma opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao){
            case 0:
                sair = TRUE;
            break;

            case 1:
                botarNaPilhaDeRoupas(pilha);
            break;

            case 2:
                lavarUmaPeca(pilha);
            break;

            default: printf("Opção inválida.\n");
        }

        exibirBagunca(pilha);
    }

    lavarAsRoupas(pilha);
    free(pilha);

    return 0;
}

void exibirMenu(){
    printf("\n========================================\n");
    printf("0. sair\n");
    printf("1. botar na pilha das roupas\n");
    printf("2. colocar a ultima peça para lavar\n");
    printf("========================================\n");
}

char *pegarNomeDaRoupa(){
    char *vestimenta = malloc(30*sizeof(char));
    if (vestimenta == NULL)
        return NULL;

    printf("Digite o nome da roupa a ser jogada na pilha: ");
    fgets(vestimenta, 30, stdin);

    return vestimenta;
}

void botarNaPilhaDeRoupas(pilhaRoupas *pilha){
    roupa *nova = malloc(sizeof(roupa));
    if (nova == NULL)
        return;

    nova->nome = pegarNomeDaRoupa();
    if (nova->nome == NULL)
        return;

    nova->abaixo = pilha->topo;
    pilha->topo = nova;
}

void lavarUmaPeca(pilhaRoupas *pilha){
    if (pilha->topo == NULL)
        return;

    roupa *acessorio = pilha->topo;
    pilha->topo = pilha->topo->abaixo;
    free(acessorio->nome);
    free(acessorio);
}

void exibirBagunca(pilhaRoupas *pilha){
    roupa *acessorio = pilha->topo;

    printf("\nA Sujeira:\n");
    while (acessorio != NULL){
        printf("%s", acessorio->nome);
        acessorio = acessorio->abaixo;
    }
    printf("\n");
}

void lavarAsRoupas(pilhaRoupas *pilha){
    roupa *acessorio;

    while (pilha->topo){
        acessorio = pilha->topo;
        pilha->topo = pilha->topo->abaixo;
        free(acessorio->nome);
        free(acessorio);
    }
}
