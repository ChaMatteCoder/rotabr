#include <string.h>

#include "grafo.h"

void grafo_iniciar(Grafo *g)
{
    int i, j;

    g->num_cidades = 0;

    /* Zero em toda a matriz: ainda nao existe nenhuma estrada. */
    for (i = 0; i < MAX_CIDADES; i++) {
        for (j = 0; j < MAX_CIDADES; j++) {
            g->distancia[i][j] = 0;
        }
    }
}

int grafo_adicionar_cidade(Grafo *g, const char *nome)
{
    int indice;

    if (g->num_cidades == MAX_CIDADES) {
        return -1;
    }

    /* A nova cidade ocupa a proxima posicao livre do vetor. */
    indice = g->num_cidades;
    strcpy(g->nomes[indice], nome);
    g->num_cidades++;

    return indice;
}

void grafo_adicionar_estrada(Grafo *g, int a, int b, int km)
{
    /* Mao dupla: a mesma distancia nos dois sentidos. */
    g->distancia[a][b] = km;
    g->distancia[b][a] = km;
}

int grafo_vizinhos(const Grafo *g, int cidade, int vizinhos[])
{
    int i;
    int quantidade = 0;

    /* Percorre a linha da cidade na matriz procurando estradas. */
    for (i = 0; i < g->num_cidades; i++) {
        if (g->distancia[cidade][i] > 0) {
            vizinhos[quantidade] = i;
            quantidade++;
        }
    }

    return quantidade;
}

void grafo_ordenar_por_nome(const Grafo *g, int cidades[], int quantidade)
{
    int i, j, atual;

    /* Ordenacao por insercao: cada elemento e colocado na posicao
     * certa entre os que ja foram ordenados antes dele. */
    for (i = 1; i < quantidade; i++) {
        atual = cidades[i];
        j = i - 1;

        while (j >= 0 && strcmp(g->nomes[cidades[j]], g->nomes[atual]) > 0) {
            cidades[j + 1] = cidades[j];
            j--;
        }

        cidades[j + 1] = atual;
    }
}
