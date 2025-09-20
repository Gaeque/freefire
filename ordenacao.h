#ifndef ORDENACAO_H
#define ORDENACAO_H

#include <stdio.h>

typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

/* Algoritmos de ordenacao - cada um conta comparacoes via ponteiro */
void bubbleSortNome(Componente arr[], int n, long long* comparacoes);
void insertionSortTipo(Componente arr[], int n, long long* comparacoes);
void selectionSortPrioridade(Componente arr[], int n, long long* comparacoes);

/* Busca binaria por nome (retorna indice ou -1). Recebe ponteiro para contador de comparacoes */
int buscaBinariaPorNome(Componente arr[], int n, const char* chave, long long* comparacoes);

/* Utilitários */
void mostrarComponentes(Componente arr[], int n);
int isSortedByName(Componente arr[], int n);

#endif
