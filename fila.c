#include <stdio.h>
#include <stdlib.h>

typedef struct NODE{
    int valor;
    struct NODE *prox;
}NODE;

typedef struct QUEUE{
    int size;
    NODE *front;
    NODE *rear;
}QUEUE;


QUEUE *criar_fila(){

    QUEUE *fila = (QUEUE *)malloc(sizeof(QUEUE));

    fila->size = 0;
    fila->front = NULL;
    fila->rear = NULL;

    return fila;
}

int queue_vazia(QUEUE *fila){
    return (fila->front == NULL && fila->rear == NULL);
}

void push(int valor, QUEUE *fila){

    NODE *novo_valor = (NODE *)malloc(sizeof(NODE));
    NODE *fim_da_fila = fila->rear;

    novo_valor->valor = valor;
    novo_valor->prox = fim_da_fila;


    if(queue_vazia(fila)){
        fila->front = novo_valor;
    }
    
    fila->rear = novo_valor;

    fila->size++;

    printf("  [push] %d enfileirado. Tamanho: %d\n\n", valor, fila->size);
}

void pop(QUEUE *fila){

    if(queue_vazia(fila)){
        printf("  [warning] Fila vazia\n\n");
        return;
    }

    NODE *fim_da_fila = fila->rear;
    NODE *elemento_removido = fila->front;
    int valor_removido = elemento_removido->valor;
    
    while(1){
        if(fim_da_fila->prox == elemento_removido){
            
            fila->front = fim_da_fila;
            fila->front->prox = NULL;
            free(elemento_removido);
            fila->size--;
            break;
        }

        fim_da_fila = fim_da_fila->prox;
    }

    printf("  [pop] %d desefileirado. Tamanho: %d\n\n", valor_removido, fila->size);
}

void list(QUEUE *fila){

    if(queue_vazia(fila)){
        printf("  [warning] Fila vazia\n\n");
        return;
    }

    NODE *elemento = fila->rear;

    printf("REAR\n");
    while(elemento != NULL){
        
        printf("%d\n", elemento->valor);
        elemento = elemento->prox;
    }
    printf("HEAD\n\n");
}





int main(){
    
    int escolha;
    int condicao = 1;
    int valor;

    QUEUE *fila = criar_fila();

    while(condicao){
        printf("Escolha a operacao\n");
        printf("1 - Enfileirar\n");
        printf("2 - Desemfileirar\n");
        printf("3 - printar a fila\n");
        printf("0 - Sair\n");

        printf("\nEscolha: ");
        scanf("%d", &escolha);

        switch (escolha){
            case 1:{
                /* empilhar */
                printf("\nNumero para enfileirar: ");
                scanf("%d", &valor);

                push(valor, fila);

                break;
            }

            case 2:{
                /* desempilhar */
                pop(fila);

                break;
            }
            case 3:{
                /* printar a pilha */
                list(fila); 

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