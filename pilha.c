#include <stdio.h>
#include <stdlib.h>

typedef struct NODE{
    int valor;
    struct NODE *prox;
}NODE;

typedef struct STACK{
    int size;
    NODE *head;
}STACK;



STACK *criarPilha(){

    STACK *pilha = (STACK *)malloc(sizeof(STACK));

    pilha->size = 0;
    pilha->head = NULL;

    return pilha;
}



void push(int valor, STACK *pilha){

    NODE *novo_elemento = (NODE *)malloc(sizeof(NODE));

    novo_elemento->valor = valor;
    novo_elemento->prox = pilha->head;

    pilha->head = novo_elemento;
    pilha->size++;

    printf("  [push] %d empilhado. Tamanho: %d\n\n", valor, pilha->size);
}

void pop(STACK *pilha){

    if(stack_vazia(pilha)){
        printf("Pilha vazia\n");
        return;
    }

    NODE *elemento_removido = pilha->head;

    pilha->head = elemento_removido->prox;

    int valor_removido = elemento_removido->valor;

    free(elemento_removido);

    pilha->size--;

    printf("  [pop] %d desempilhado. Tamanho: %d\n\n", valor_removido, pilha->size);
}

void list(STACK *pilha){

    if(stack_vazia(pilha)){
        printf("Pilha vazia\n");
        return;
    }

    NODE *elemento = pilha->head;

    printf("HEAD\n");
    while(elemento != NULL){

        printf("%d\n", elemento->valor);
        elemento = elemento->prox;
    }
    printf("\n\n");
}

int stack_vazia(STACK *pilha){
    return pilha->head == NULL;
}


int main(){

    STACK *pilha = criarPilha();

    int escolha;
    int condicao = 1;
    int valor;

    while(condicao){
        printf("Escolha a operacao\n");
        printf("1 - Empilhar\n");
        printf("2 - Desempilhar\n");
        printf("3 - printar a pilha\n");
        printf("0 - Sair\n");

        printf("\nEscolha: ");
        scanf("%d", &escolha);

        switch (escolha){
            case 1:{
                /* empilhar */
                printf("\nNumero para empilhar: ");
                scanf("%d", &valor);

                push(valor, pilha);

                break;
            }

            case 2:{
                /* desempilhar */
                pop(pilha);

                break;
            }
            case 3:{
                /* printar a pilha */
                list(pilha); 

                break;
            }
            case 0:{
                printf("Saindo...");
                condicao = 0;

                break;
            }
            default:{
                printf(" [error] ! Opcao invalida !");
                break;
            }
        }
    }

    return 0;
}