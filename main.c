#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ordenacao.h"

/*
 * main.c
 * Módulo interativo que permite cadastrar componentes e escolher estratégias de ordenação,
 * executar algoritmo (bubble/insertion/selection), medir comparações e tempo, e realizar busca binária por nome.
 */

#define MAX_COMPONENTES 20

int main() {
    Componente comps[MAX_COMPONENTES];
    int n = 0;
    char buffer[128];

    printf("=== Desafio: Mestre - Organizacao de Componentes ===\n");
    printf("Cadastre até %d componentes. Para parar, deixe o nome vazio.\n", MAX_COMPONENTES);

    for (int i = 0; i < MAX_COMPONENTES; ++i) {
        printf("\nComponente %d\n", i+1);
        printf("Nome: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) break;
        // remove newline
        buffer[strcspn(buffer, "\\n")] = '\\0';
        if (strlen(buffer) == 0) break;
        strncpy(comps[i].nome, buffer, sizeof(comps[i].nome)-1);
        comps[i].nome[sizeof(comps[i].nome)-1] = '\\0';

        printf("Tipo: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) break;
        buffer[strcspn(buffer, "\\n")] = '\\0';
        strncpy(comps[i].tipo, buffer, sizeof(comps[i].tipo)-1);
        comps[i].tipo[sizeof(comps[i].tipo)-1] = '\\0';

        printf("Prioridade (1-10): ");
        if (!fgets(buffer, sizeof(buffer), stdin)) break;
        comps[i].prioridade = atoi(buffer);

        n++;
    }

    if (n == 0) {
        printf("Nenhum componente cadastrado. Saindo.\n");
        return 0;
    }

    int opc = 0;
    while (1) {
        printf("\n--- Menu ---\n");
        printf("1) Bubble Sort por NOME (string)\n");
        printf("2) Insertion Sort por TIPO (string)\n");
        printf("3) Selection Sort por PRIORIDADE (int)\n");
        printf("4) Busca binaria por NOME (requer ordenacao por NOME)\n");
        printf("5) Mostrar componentes atuais\n");
        printf("6) Sair\n");
        printf("Escolha: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) break;
        opc = atoi(buffer);

        if (opc == 6) break;

        if (opc >=1 && opc <=3) {
            // make a copy to sort so user sees comparisons/time for this algorithm without destroying original order
            Componente copy[MAX_COMPONENTES];
            memcpy(copy, comps, sizeof(Componente)*n);

            long long comparisons = 0;
            clock_t start = clock();
            if (opc == 1) {
                bubbleSortNome(copy, n, &comparisons);
                printf("== Bubble Sort por NOME concluido ==\n");
            } else if (opc == 2) {
                insertionSortTipo(copy, n, &comparisons);
                printf("== Insertion Sort por TIPO concluido ==\n");
            } else {
                selectionSortPrioridade(copy, n, &comparisons);
                printf("== Selection Sort por PRIORIDADE concluido ==\n");
            }
            clock_t end = clock();
            double elapsed = ((double)(end - start)) / CLOCKS_PER_SEC;

            printf("Comparações: %lld\n", comparisons);
            printf("Tempo (segundos): %.6f\n", elapsed);

            printf("\nComponentes ordenados:\n");
            mostrarComponentes(copy, n);

            // if the user picked name sort, offer to copy back as current order
            if (opc == 1) {
                printf("\nDeseja tornar esta ordenacao (por NOME) a ordem atual? (s/n): ");
                if (!fgets(buffer, sizeof(buffer), stdin)) break;
                if (buffer[0] == 's' || buffer[0] == 'S') {
                    memcpy(comps, copy, sizeof(Componente)*n);
                    printf("Ordem atual atualizada para ordenacao por NOME.\n");
                }
            }
        } else if (opc == 4) {
            printf("Digite o nome do componente a buscar: ");
            if (!fgets(buffer, sizeof(buffer), stdin)) break;
            buffer[strcspn(buffer, "\\n")] = '\\0';
            // busca binaria requer que comps esteja ordenado por nome
            // quick check: perform a safe binary search but warn if not sorted
            if (!isSortedByName(comps, n)) {
                printf("AVISO: O vetor atual NÃO parece ordenado por nome. Para usar busca binaria, ordene por NOME primeiro (menu 1) e confirme atualizar a ordem atual.\n");
            } else {
                long long comparacoes = 0;
                int idx = buscaBinariaPorNome(comps, n, buffer, &comparacoes);
                printf("Comparacoes durante busca: %lld\n", comparacoes);
                if (idx >= 0) {
                    printf("Componente encontrado na posicao %d:\n", idx);
                    printf("  Nome: %s | Tipo: %s | Prioridade: %d\n", comps[idx].nome, comps[idx].tipo, comps[idx].prioridade);
                } else {
                    printf("Componente NAO encontrado.\n");
                }
            }
        } else if (opc == 5) {
            mostrarComponentes(comps, n);
        } else {
            printf("Opcao invalida.\n");
        }
    }

    printf("Saindo. Obrigado!\n");
    return 0;
}
