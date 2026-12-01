#ifndef HASH_H
#define HASH_H

#include "grafo.h" /* MAX_NOME */

#define TAM_HASH 53

/* Um no da lista: guarda uma cidade e aponta para a proxima. */
typedef struct No {
    char nome[MAX_NOME];
    int indice; /* indice da cidade no grafo */
    struct No *proximo;
} No;

/* Deixa todas as posicoes da tabela vazias. */
void hash_iniciar(No *tabela[]);

/* Calcula a posicao (0 a 52) de um nome com a funcao djb2. */
int hash_posicao(const char *nome);

/* Guarda o nome e o indice da cidade na tabela.
 * Retorna 1 se deu certo, ou 0 se faltou memoria. */
int hash_inserir(No *tabela[], const char *nome, int indice);

/* Retorna o indice da cidade, ou -1 se ela nao existe. */
int hash_buscar(No *tabela[], const char *nome);

/* Libera a memoria de todas as listas. */
void hash_liberar(No *tabela[]);

#endif
