#include <stdio.h>
#include <string.h>
#include "ordenacao.h"

/*
 * ordenacao.c
 * Implementacao dos algoritmos e utilitarios.
 */

/* Bubble sort por nome (lexicográfico) */
void bubbleSortNome(Componente arr[], int n, long long* comparacoes) {
    if (comparacoes) *comparacoes = 0;
    for (int i = 0; i < n-1; ++i) {
        for (int j = 0; j < n-1-i; ++j) {
            if (comparacoes) (*comparacoes)++;
            if (strcmp(arr[j].nome, arr[j+1].nome) > 0) {
                Componente tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
            }
        }
    }
}

/* Insertion sort por tipo (lexicográfico) */
void insertionSortTipo(Componente arr[], int n, long long* comparacoes) {
    if (comparacoes) *comparacoes = 0;
    for (int i = 1; i < n; ++i) {
        Componente key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            if (comparacoes) (*comparacoes)++;
            if (strcmp(arr[j].tipo, key.tipo) > 0) {
                arr[j+1] = arr[j];
                j--;
            } else break;
        }
        arr[j+1] = key;
    }
}

/* Selection sort por prioridade (menor para maior) */
void selectionSortPrioridade(Componente arr[], int n, long long* comparacoes) {
    if (comparacoes) *comparacoes = 0;
    for (int i = 0; i < n-1; ++i) {
        int minIdx = i;
        for (int j = i+1; j < n; ++j) {
            if (comparacoes) (*comparacoes)++;
            if (arr[j].prioridade < arr[minIdx].prioridade) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Componente tmp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = tmp;
        }
    }
}

/* Busca binaria por nome (assume ordenado por nome). Retorna indice ou -1 */
int buscaBinariaPorNome(Componente arr[], int n, const char* chave, long long* comparacoes) {
    int lo = 0, hi = n - 1;
    if (comparacoes) *comparacoes = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (comparacoes) (*comparacoes)++;
        int cmp = strcmp(arr[mid].nome, chave);
        if (cmp == 0) return mid;
        else if (cmp < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

/* Exibe vetor formatado */
void mostrarComponentes(Componente arr[], int n) {
    printf("\nLista de componentes (%d):\n", n);
    for (int i = 0; i < n; ++i) {
        printf(" %2d) Nome: %-25s | Tipo: %-12s | Prioridade: %d\n", i, arr[i].nome, arr[i].tipo, arr[i].prioridade);
    }
}

/* Verifica rapidamente se está ordenado por nome (lexicográfico não estrito) */
int isSortedByName(Componente arr[], int n) {
    for (int i = 0; i < n-1; ++i) {
        if (strcmp(arr[i].nome, arr[i+1].nome) > 0) return 0;
    }
    return 1;
}
