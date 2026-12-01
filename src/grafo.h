#ifndef GRAFO_H
#define GRAFO_H

/*
 * Grafo do RotaBR
 *
 * Guarda ate 50 cidades e as estradas entre elas.
 * O grafo e nao direcionado (estrada de mao dupla) e ponderado (km).
 *
 * Representacao: matriz de adjacencia.
 *   distancia[a][b] > 0  -> existe estrada entre a e b com esse km
 *   distancia[a][b] == 0 -> nao existe estrada
 *
 * Cada cidade e identificada por um indice (0, 1, 2, ...), na ordem
 * em que foi cadastrada. O nome da cidade fica no vetor "nomes".
 */

#define MAX_CIDADES 50
#define MAX_NOME 51 /* 50 caracteres + 1 para o '\0' */

typedef struct {
    int num_cidades;
    char nomes[MAX_CIDADES][MAX_NOME];
    int distancia[MAX_CIDADES][MAX_CIDADES];
} Grafo;

/* Deixa o grafo vazio: nenhuma cidade e nenhuma estrada. */
void grafo_iniciar(Grafo *g);

/* Cadastra uma cidade nova.
 * Retorna o indice da cidade, ou -1 se o grafo ja tem 50 cidades. */
int grafo_adicionar_cidade(Grafo *g, const char *nome);

/* Cadastra uma estrada de mao dupla entre as cidades a e b. */
void grafo_adicionar_estrada(Grafo *g, int a, int b, int km);

/* Preenche o vetor "vizinhos" com os indices das cidades ligadas
 * diretamente a "cidade". Retorna quantos vizinhos foram encontrados. */
int grafo_vizinhos(const Grafo *g, int cidade, int vizinhos[]);

/* Ordena um vetor de indices de cidades pela ordem alfabetica dos nomes.
 * Usado por VIZINHOS e tambem pode ser usado por ALCANCE e REGIOES. */
void grafo_ordenar_por_nome(const Grafo *g, int cidades[], int quantidade);

/* Algoritmo de Dijkstra (versao simples, sem heap).
 * Calcula o menor caminho de "origem" ate "destino".
 * Retorna a distancia total em km, ou -1 se nao existe caminho.
 * O vetor "anterior" recebe, para cada cidade, a cidade que vem antes
 * dela no menor caminho (-1 para a origem). */
int grafo_dijkstra(const Grafo *g, int origem, int destino, int anterior[]);

/* Usa o vetor "anterior" do Dijkstra para montar o caminho na ordem
 * origem -> destino dentro do vetor "caminho".
 * Retorna quantas cidades o caminho tem. */
int grafo_montar_caminho(const int anterior[], int destino, int caminho[]);

/* Busca em largura (BFS) com fila.
 * Preenche "alcancadas" com as cidades que da para chegar saindo da
 * origem (sem contar a origem). Retorna quantas foram encontradas. */
int grafo_alcance(const Grafo *g, int origem, int alcancadas[]);

/* Separa o mapa em regioes usando busca em profundidade (DFS).
 * "ordem" tem todas as cidades, na ordem em que serao visitadas.
 * Preenche regiao[i] com o numero da regiao da cidade i (1, 2, ...).
 * Retorna quantas regioes existem. */
int grafo_regioes(const Grafo *g, const int ordem[], int regiao[]);

#endif
