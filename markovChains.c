//=========================== Markov Chains =============================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int condition = 1;
    int quantidadeEstados;
    int i, j, k;

    while (condition) {
        printf("\n\n\n=========== Cadeias de Markov =============\n");
        printf("Digite 0 na quantidade para sair do programa.\n\n");
        
        printf("Quantidade de estados possiveis: ");
        if (scanf(" %d", &quantidadeEstados) != 1 || quantidadeEstados <= 0) {
            printf("Saindo do programa...\n");
            break;
        }

        // Alocação das strings dos estados
        char **estados = malloc(quantidadeEstados * sizeof(char *));
        for (i = 0; i < quantidadeEstados; i++) {
            estados[i] = malloc(100 * sizeof(char));
        }

        printf("\nInsira cada um dos estados (o 1o sera o estado inicial v1):\n");
        for (i = 0; i < quantidadeEstados; i++) {
            printf("%do estado: ", i + 1);
            scanf(" %[^\n]", estados[i]);
        }

        char estadoFinal[100];
        printf("\nInsira qual vai ser o estado final: ");
        scanf(" %[^\n]", estadoFinal);
        
        int passos;
        printf("\nInsira quantos passos (transicoes) deseja simular: ");
        scanf(" %d", &passos);

        // Alocação da Matriz de Transição
        float **matrizTransicao = malloc(quantidadeEstados * sizeof(float *));
        for (i = 0; i < quantidadeEstados; i++) {
            matrizTransicao[i] = malloc(quantidadeEstados * sizeof(float));
        }

        
        printf("\n--- Informe as chances de transicao (ex: 0.5) ---\n");
        printf("(A soma das chances de cada linha deve ser igual a 1)\n");

        for (i = 0; i < quantidadeEstados; i++) {
            float soma;

            do {
                soma = 0.0f; // Zera a soma a cada tentativa da linha
                printf("\n--- Transições a partir do estado [%s] ---\n", estados[i]);

                for (j = 0; j < quantidadeEstados; j++) {
                    printf("De [%s] para [%s]: ", estados[i], estados[j]);
                    scanf(" %f", &matrizTransicao[i][j]);

                    soma += matrizTransicao[i][j];
                }

                // Conferência simples
                if (soma != 1.0f) {
                    printf("\n[ERRO]: A soma deu %.2f! A soma de uma linha DEVE ser igual a 1.\n", soma);
                    printf("Por favor, digite a linha [%s] novamente.\n", estados[i]);
                }

            } while (soma != 1.0f); // Repete a linha se for diferente de 1
        }  

        // Alocação dos vetores de probabilidade
        float *vetor = malloc(quantidadeEstados * sizeof(float));
        float *vetorAux = malloc(quantidadeEstados * sizeof(float));

        // Define o estado inicial v1 no índice 0
        vetorAux[0] = 1.0/3.0; // Estado inicial com probabilidade 1/3
        for (i = 1; i < quantidadeEstados; i++) {
            vetorAux[i] = (1.0/3.0);
        }

        // =======================================================
        // LÓGICA DE MARKOV
        // =======================================================
        for (i = 0; i < passos; i++) {
            // 1. Zera o vetor resultado do passo atual
            for (k = 0; k < quantidadeEstados; k++) {
                vetor[k] = 0.0f;
            }

            // 2. Multiplica vetorAux (estado atual) pela Matriz de Transição
            for (j = 0; j < quantidadeEstados; j++) {
                for (k = 0; k < quantidadeEstados; k++) {
                    vetor[k] += vetorAux[j] * matrizTransicao[j][k];
                }
            }

            // 3. Atualiza o vetorAux com o resultado para ser usado no próximo passo
            for (k = 0; k < quantidadeEstados; k++) {
                vetorAux[k] = vetor[k];
            }
        }

        // =======================================================
        // EXIBIÇÃO DOS RESULTADOS
        // =======================================================
        printf("\n================ RESULTADOS ================\n");
        printf("Vetor de probabilidades apos %d passo(s):\n", passos);
        
        int indiceFinal = -1;
        for (i = 0; i < quantidadeEstados; i++) {
            printf("Probabilidade de estar em [%s]: %.4f (%.2f%%)\n", 
                   estados[i], vetor[i], vetor[i] * 100);

            // Mapeia qual é o índice do estado final digitado
            if (strcmp(estados[i], estadoFinal) == 0) {
                indiceFinal = i;
            }
        }

        if (indiceFinal != -1) {
            printf("\n-> A chance de ir de [%s] para [%s] em %d passos e: >>> %.2f%% <<<\n",
                   estados[0], estadoFinal, passos, vetor[indiceFinal] * 100);
        } else {
            printf("\n[Aviso]: O estado final '%s' não foi encontrado na lista de estados.\n", estadoFinal);
        }
        printf("============================================\n");

        // Liberação de Memória
        for (i = 0; i < quantidadeEstados; i++) {
            free(matrizTransicao[i]);
            free(estados[i]);
        }
        free(matrizTransicao);
        free(estados);
        free(vetor);
        free(vetorAux);

        // Opção para recomeçar ou sair
        int opcao;
        printf("\nDeseja fazer outro calculo? (1 - Sim / 0 - Sair): ");
        scanf(" %d", &opcao);
        if (opcao == 0) {
            condition = 0;

            printf("\n\nSaindo ...\n\n");
        }
    }

    return 0;
}