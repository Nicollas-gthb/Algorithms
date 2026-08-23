#include <stdio.h>

int lerBit(const char *nome) {
    int valor;
    do {
        printf("%s (0 ou 1): ", nome);
        scanf("%d", &valor);
        if (valor != 0 && valor != 1) {
            printf("Entrada invalida! Digite apenas 0 ou 1.\n");
        }
    } while (valor != 0 && valor != 1);
    return valor;
}

int main() {
    int opcao, a, b;

    do {
        printf("\n=========== Portas Logicas ===========\n");
        printf("[1] AND\n");
        printf("[2] OR\n");
        printf("[3] NOT\n");
        printf("[0] Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                a = lerBit("Primeiro Valor");
                b = lerBit("Segundo Valor");
                printf("\n--> Resultado: %d AND %d = [%d]\n", a, b, a && b);
                break;

            case 2:
                a = lerBit("Primeiro Valor");
                b = lerBit("Segundo Valor");
                printf("\n--> Resultado: %d OR %d = [%d]\n", a, b, a || b);
                break;

            case 3:
                a = lerBit("Valor");
                printf("\n--> Resultado: NOT %d = [%d]\n", a, !a);
                break;

            case 0:
                printf("\nSaindo do programa...\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}