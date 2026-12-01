#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grafo.h"
#include "hash.h"

/* Le o nome em um espaco maior que MAX_NOME para conseguir
 * perceber quando o usuario digitou um nome grande demais. */
#define TAM_LEITURA 64

/* Tira o '\n' (e o '\r' de arquivos do Windows) do fim da linha. */
void remover_fim_de_linha(char *linha)
{
    linha[strcspn(linha, "\r\n")] = '\0';
}

/* Retorna 1 se o caractere e letra sem acento, numero ou '_'. */
int caractere_valido(char c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') ||
           c == '_';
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
        if (!caractere_valido(nome[i])) {
            return 0;
        }
    }

    return 1;
}

/* CIDADE <nome>
 * Nao imprime nada quando da certo. */
void comando_cidade(Grafo *g, No *tabela[], const char *linha)
{
    char nome[TAM_LEITURA];
    char sobra[2];
    int indice;

    /* "sobra" detecta uma palavra a mais, como em "CIDADE Sao Paulo":
     * o nome nao pode ter espaco, entao isso e um erro. */
    if (sscanf(linha, "%*s %63s %1s", nome, sobra) != 1 || !nome_valido(nome)) {
        printf("ERRO: nome de cidade invalido\n");
        return;
    }

    if (hash_buscar(tabela, nome) != -1) {
        printf("ERRO: cidade %s ja cadastrada\n", nome);
        return;
    }

    indice = grafo_adicionar_cidade(g, nome);
    if (indice == -1) {
        printf("ERRO: limite de %d cidades atingido\n", MAX_CIDADES);
        return;
    }

    /* Guarda a cidade na hash para encontrar pelo nome depois. */
    if (!hash_inserir(tabela, nome, indice)) {
        printf("ERRO: memoria insuficiente\n");
        exit(EXIT_FAILURE);
    }
}

/* ESTRADA <cidade1> <cidade2> <km>
 * Nao imprime nada quando da certo. */
void comando_estrada(Grafo *g, No *tabela[], const char *linha)
{
    char nome_a[TAM_LEITURA];
    char nome_b[TAM_LEITURA];
    int km;
    int a, b;

    if (sscanf(linha, "%*s %63s %63s %d", nome_a, nome_b, &km) != 3) {
        printf("ERRO: use ESTRADA <cidade1> <cidade2> <km>\n");
        return;
    }

    a = hash_buscar(tabela, nome_a);
    if (a == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome_a);
        return;
    }

    b = hash_buscar(tabela, nome_b);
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
void comando_vizinhos(const Grafo *g, No *tabela[], const char *linha)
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

    cidade = hash_buscar(tabela, nome);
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
void comando_rota(const Grafo *g, No *tabela[], const char *linha)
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

    origem = hash_buscar(tabela, nome_origem);
    if (origem == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome_origem);
        return;
    }

    destino = hash_buscar(tabela, nome_destino);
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

/* HASH <cidade>
 * Mostra a posicao da cidade na tabela hash. */
void comando_hash(No *tabela[], const char *linha)
{
    char nome[TAM_LEITURA];

    printf("> %s\n", linha);

    if (sscanf(linha, "%*s %63s", nome) != 1) {
        printf("ERRO: use HASH <cidade>\n");
        return;
    }

    if (hash_buscar(tabela, nome) == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }

    printf("%s -> posicao %d\n", nome, hash_posicao(nome));
}

/* ALCANCE <cidade>
 * Lista as cidades alcancaveis, em ordem alfabetica. */
void comando_alcance(const Grafo *g, No *tabela[], const char *linha)
{
    char nome[TAM_LEITURA];
    int alcancadas[MAX_CIDADES];
    int origem, quantidade, i;

    printf("> %s\n", linha);

    if (sscanf(linha, "%*s %63s", nome) != 1) {
        printf("ERRO: use ALCANCE <cidade>\n");
        return;
    }

    origem = hash_buscar(tabela, nome);
    if (origem == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }

    quantidade = grafo_alcance(g, origem, alcancadas);
    grafo_ordenar_por_nome(g, alcancadas, quantidade);

    if (quantidade == 0) {
        printf("Nenhuma cidade alcancavel\n");
        return;
    }

    for (i = 0; i < quantidade; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%s", g->nomes[alcancadas[i]]);
    }
    printf("\n");
}

/* REGIOES
 * Lista os grupos de cidades ligadas entre si. */
void comando_regioes(const Grafo *g, const char *linha)
{
    int ordem[MAX_CIDADES];
    int regiao[MAX_CIDADES];
    int quantidade, r, i;

    printf("> %s\n", linha);

    /* Com as cidades em ordem alfabetica, as regioes
     * tambem saem ordenadas pela primeira cidade. */
    for (i = 0; i < g->num_cidades; i++) {
        ordem[i] = i;
    }
    grafo_ordenar_por_nome(g, ordem, g->num_cidades);

    quantidade = grafo_regioes(g, ordem, regiao);
    printf("%d regioes\n", quantidade);

    for (r = 1; r <= quantidade; r++) {
        printf("Regiao %d:", r);

        /* Imprime so as cidades que pertencem a esta regiao. */
        for (i = 0; i < g->num_cidades; i++) {
            if (regiao[ordem[i]] == r) {
                printf(" %s", g->nomes[ordem[i]]);
            }
        }
        printf("\n");
    }
}

int main(void)
{
    Grafo grafo;
    No *tabela[TAM_HASH];
    char linha[256];
    char comando[16];

    grafo_iniciar(&grafo);
    hash_iniciar(tabela);

    while (fgets(linha, sizeof linha, stdin) != NULL) {
        remover_fim_de_linha(linha);

        if (sscanf(linha, "%15s", comando) != 1) {
            continue; /* linha em branco */
        }

        if (strcmp(comando, "FIM") == 0) {
            break;
        } else if (strcmp(comando, "CIDADE") == 0) {
            comando_cidade(&grafo, tabela, linha);
        } else if (strcmp(comando, "ESTRADA") == 0) {
            comando_estrada(&grafo, tabela, linha);
        } else if (strcmp(comando, "VIZINHOS") == 0) {
            comando_vizinhos(&grafo, tabela, linha);
        } else if (strcmp(comando, "ROTA") == 0) {
            comando_rota(&grafo, tabela, linha);
        } else if (strcmp(comando, "HASH") == 0) {
            comando_hash(tabela, linha);
        } else if (strcmp(comando, "ALCANCE") == 0) {
            comando_alcance(&grafo, tabela, linha);
        } else if (strcmp(comando, "REGIOES") == 0) {
            comando_regioes(&grafo, linha);
        } else {
            fprintf(stderr, "Comando desconhecido: %s\n", comando);
        }
    }

    /* Libera a memoria da hash antes de sair. */
    hash_liberar(tabela);

    return ferror(stdin) ? EXIT_FAILURE : EXIT_SUCCESS;
}
