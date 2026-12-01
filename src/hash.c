#include <stdlib.h>
#include <string.h>

#include "hash.h"

void hash_iniciar(No *tabela[])
{
    int i;

    for (i = 0; i < TAM_HASH; i++) {
        tabela[i] = NULL;
    }
}

int hash_posicao(const char *nome)
{
    unsigned int hash = 5381;
    int i;

    /* Mistura cada letra do nome no valor da hash. */
    for (i = 0; nome[i] != '\0'; i++) {
        hash = hash * 33 + (unsigned char) nome[i];
    }

    /* O resto da divisao fica sempre entre 0 e 52. */
    return hash % TAM_HASH;
}

int hash_inserir(No *tabela[], const char *nome, int indice)
{
    int posicao = hash_posicao(nome);
    No *novo = malloc(sizeof(No));
    No *atual;

    if (novo == NULL) {
        return 0;
    }

    strcpy(novo->nome, nome);
    novo->indice = indice;
    novo->proximo = NULL;

    /* Posicao vazia: o novo no e o primeiro da lista. */
    if (tabela[posicao] == NULL) {
        tabela[posicao] = novo;
        return 1;
    }

    /* Colisao: anda ate o fim da lista e coloca o novo no la. */
    atual = tabela[posicao];
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }
    atual->proximo = novo;

    return 1;
}

int hash_buscar(No *tabela[], const char *nome)
{
    /* Comeca no primeiro no da posicao calculada. */
    No *atual = tabela[hash_posicao(nome)];

    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            return atual->indice;
        }
        atual = atual->proximo;
    }

    return -1;
}

void hash_liberar(No *tabela[])
{
    No *atual, *proximo;
    int i;

    for (i = 0; i < TAM_HASH; i++) {
        atual = tabela[i];

        while (atual != NULL) {
            proximo = atual->proximo; /* guarda antes do free */
            free(atual);
            atual = proximo;
        }

        tabela[i] = NULL;
    }
}
