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

int grafo_dijkstra(const Grafo *g, int origem, int destino, int anterior[])
{
    int distancia[MAX_CIDADES]; /* menor distancia conhecida ate cada cidade */
    int visitada[MAX_CIDADES];  /* 1 quando a distancia da cidade ja e definitiva */
    int i, passo, atual, nova;

    /* No comeco, nenhuma cidade foi alcancada (-1 = "infinito"). */
    for (i = 0; i < g->num_cidades; i++) {
        distancia[i] = -1;
        visitada[i] = 0;
        anterior[i] = -1;
    }
    distancia[origem] = 0;

    for (passo = 0; passo < g->num_cidades; passo++) {
        /* 1) Escolhe a cidade nao visitada com a menor distancia,
         *    procurando no vetor (por isso e a versao "sem heap"). */
        atual = -1;
        for (i = 0; i < g->num_cidades; i++) {
            if (!visitada[i] && distancia[i] != -1 &&
                (atual == -1 || distancia[i] < distancia[atual])) {
                atual = i;
            }
        }

        /* Nenhuma cidade alcancavel sobrou: o resto esta isolado. */
        if (atual == -1) {
            break;
        }

        visitada[atual] = 1;

        /* Chegamos ao destino: a distancia dele nao muda mais. */
        if (atual == destino) {
            break;
        }

        /* 2) Relaxamento: tenta melhorar a distancia dos vizinhos
         *    passando pela cidade atual. */
        for (i = 0; i < g->num_cidades; i++) {
            if (g->distancia[atual][i] > 0 && !visitada[i]) {
                nova = distancia[atual] + g->distancia[atual][i];

                if (distancia[i] == -1 || nova < distancia[i]) {
                    distancia[i] = nova;
                    anterior[i] = atual;
                }
            }
        }
    }

    return distancia[destino];
}

int grafo_montar_caminho(const int anterior[], int destino, int caminho[])
{
    int invertido[MAX_CIDADES];
    int quantidade = 0;
    int cidade = destino;
    int i;

    /* Volta do destino ate a origem seguindo o vetor "anterior".
     * Assim o caminho sai ao contrario: destino, ..., origem. */
    while (cidade != -1) {
        invertido[quantidade] = cidade;
        quantidade++;
        cidade = anterior[cidade];
    }

    /* Desinverte para ficar na ordem origem -> destino. */
    for (i = 0; i < quantidade; i++) {
        caminho[i] = invertido[quantidade - 1 - i];
    }

    return quantidade;
}
