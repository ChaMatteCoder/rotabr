#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grafo.h"

/* Le o nome em um espaco maior que MAX_NOME para conseguir
 * perceber quando o usuario digitou um nome grande demais. */
#define TAM_LEITURA 64

/* Tira o '\n' (e o '\r' de arquivos do Windows) do fim da linha. */
void remover_fim_de_linha(char *linha)
{
    linha[strcspn(linha, "\r\n")] = '\0';
}

/* Um nome valido tem de 1 a 50 caracteres e usa apenas
 * letras sem acento, numeros e '_' (exemplo: Sao_Paulo). */
int nome_valido(const char *nome)
{
    int i;
    int tamanho = strlen(nome);

    if (tamanho == 0 || tamanho > MAX_NOME - 1) {
        return 0;
    }

    for (i = 0; i < tamanho; i++) {
        if (!isalnum((unsigned char) nome[i]) && nome[i] != '_') {
            return 0;
        }
    }

    return 1;
}

/* Devolve o indice da cidade com esse nome, ou -1 se ela nao existe.
 *
 * PROVISORIO: por enquanto procura o nome olhando cidade por cidade.
 * Quando a tabela hash da issue #2 estiver pronta, esta funcao passa
 * a chamar a busca da hash, e o resto do programa nao muda. */
int buscar_cidade(const Grafo *g, const char *nome)
{
    int i;

    for (i = 0; i < g->num_cidades; i++) {
        if (strcmp(g->nomes[i], nome) == 0) {
            return i;
        }
    }

    return -1;
}

/* CIDADE <nome>
 * Nao imprime nada quando da certo. */
void comando_cidade(Grafo *g, const char *linha)
{
    char nome[TAM_LEITURA];
    char sobra[2];

    /* "sobra" detecta uma palavra a mais, como em "CIDADE Sao Paulo":
     * o nome nao pode ter espaco, entao isso e um erro. */
    if (sscanf(linha, "%*s %63s %1s", nome, sobra) != 1 || !nome_valido(nome)) {
        printf("ERRO: nome de cidade invalido\n");
        return;
    }

    if (buscar_cidade(g, nome) != -1) {
        printf("ERRO: cidade %s ja cadastrada\n", nome);
        return;
    }

    if (grafo_adicionar_cidade(g, nome) == -1) {
        printf("ERRO: limite de %d cidades atingido\n", MAX_CIDADES);
        return;
    }

    /* Quando a hash da issue #2 estiver pronta, o nome e o indice
     * devolvido acima tambem serao inseridos na tabela aqui. */
}

/* ESTRADA <cidade1> <cidade2> <km>
 * Nao imprime nada quando da certo. */
void comando_estrada(Grafo *g, const char *linha)
{
    char nome_a[TAM_LEITURA];
    char nome_b[TAM_LEITURA];
    int km;
    int a, b;

    if (sscanf(linha, "%*s %63s %63s %d", nome_a, nome_b, &km) != 3) {
        printf("ERRO: use ESTRADA <cidade1> <cidade2> <km>\n");
        return;
    }

    a = buscar_cidade(g, nome_a);
    if (a == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome_a);
        return;
    }

    b = buscar_cidade(g, nome_b);
    if (b == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome_b);
        return;
    }

    if (a == b) {
        printf("ERRO: a estrada precisa ligar duas cidades diferentes\n");
        return;
    }

    if (km <= 0) {
        printf("ERRO: distancia deve ser um inteiro positivo\n");
        return;
    }

    grafo_adicionar_estrada(g, a, b, km);
}

/* VIZINHOS <cidade>
 * Lista as cidades ligadas diretamente, em ordem alfabetica, com o km. */
void comando_vizinhos(const Grafo *g, const char *linha)
{
    char nome[TAM_LEITURA];
    int vizinhos[MAX_CIDADES];
    int quantidade;
    int cidade;
    int i;

    printf("> %s\n", linha);

    if (sscanf(linha, "%*s %63s", nome) != 1) {
        printf("ERRO: use VIZINHOS <cidade>\n");
        return;
    }

    cidade = buscar_cidade(g, nome);
    if (cidade == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }

    quantidade = grafo_vizinhos(g, cidade, vizinhos);
    grafo_ordenar_por_nome(g, vizinhos, quantidade);

    if (quantidade == 0) {
        printf("Nenhum vizinho\n");
    }

    for (i = 0; i < quantidade; i++) {
        printf("%s %d\n", g->nomes[vizinhos[i]], g->distancia[cidade][vizinhos[i]]);
    }
}

/* ROTA <origem> <destino>
 * Mostra o menor caminho calculado pelo Dijkstra e a distancia total. */
void comando_rota(const Grafo *g, const char *linha)
{
    char nome_origem[TAM_LEITURA];
    char nome_destino[TAM_LEITURA];
    int anterior[MAX_CIDADES];
    int caminho[MAX_CIDADES];
    int origem, destino;
    int km, quantidade, i;

    printf("> %s\n", linha);

    if (sscanf(linha, "%*s %63s %63s", nome_origem, nome_destino) != 2) {
        printf("ERRO: use ROTA <origem> <destino>\n");
        return;
    }

    origem = buscar_cidade(g, nome_origem);
    if (origem == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome_origem);
        return;
    }

    destino = buscar_cidade(g, nome_destino);
    if (destino == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome_destino);
        return;
    }

    km = grafo_dijkstra(g, origem, destino, anterior);
    if (km == -1) {
        printf("SEM ROTA\n");
        return;
    }

    quantidade = grafo_montar_caminho(anterior, destino, caminho);

    /* Imprime "A -> B -> C (X km)" */
    for (i = 0; i < quantidade; i++) {
        if (i > 0) {
            printf(" -> ");
        }
        printf("%s", g->nomes[caminho[i]]);
    }
    printf(" (%d km)\n", km);
}

int main(void)
{
    Grafo grafo;
    char linha[256];
    char comando[16];

    grafo_iniciar(&grafo);

    while (fgets(linha, sizeof linha, stdin) != NULL) {
        remover_fim_de_linha(linha);

        if (sscanf(linha, "%15s", comando) != 1) {
            continue; /* linha em branco */
        }

        if (strcmp(comando, "FIM") == 0) {
            return EXIT_SUCCESS;
        } else if (strcmp(comando, "CIDADE") == 0) {
            comando_cidade(&grafo, linha);
        } else if (strcmp(comando, "ESTRADA") == 0) {
            comando_estrada(&grafo, linha);
        } else if (strcmp(comando, "VIZINHOS") == 0) {
            comando_vizinhos(&grafo, linha);
        } else if (strcmp(comando, "ROTA") == 0) {
            comando_rota(&grafo, linha);
        } else {
            fprintf(stderr, "Comando ainda nao implementado: %s\n", comando);
        }
    }

    return ferror(stdin) ? EXIT_FAILURE : EXIT_SUCCESS;
}
