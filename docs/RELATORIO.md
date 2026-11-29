# RotaBR — Relatório Técnico

**Disciplina:** Estrutura de Dados — Projeto Final\
**Integrantes:** Matheus da Silva Fernandes e Kauã\
**Repositório:** github.com/ChaMatteCoder/rotabr

> **Rascunho.** As seções 3.3, 4.3 e 4.4 e o uso da hash em 4.1 descrevem a tabela hash (#2) e os percursos BFS e DFS (#4) como planejados em `docs/ESTRUTURA.md`. Elas devem ser conferidas com o código quando essas issues forem integradas, e esta nota removida.

## 1. Introdução

O RotaBR é um programa em C, feito apenas com a biblioteca padrão, que guarda um pequeno mapa de até 50 cidades e as estradas entre elas. O programa lê comandos da entrada padrão, um por linha, e responde a consultas sobre o mapa:

| Comando | O que faz | Conteúdo usado |
| --- | --- | --- |
| `CIDADE` e `ESTRADA` | Cadastram cidades e estradas de mão dupla | Grafo e hash |
| `HASH` | Mostra a posição de uma cidade na tabela hash | Função hashing |
| `VIZINHOS` | Lista as ligações diretas de uma cidade | Grafo |
| `ROTA` | Menor caminho entre duas cidades | Dijkstra |
| `ALCANCE` | Cidades que podem ser alcançadas a partir de uma origem | BFS |
| `REGIOES` | Grupos de cidades ligadas entre si | DFS |
| `FIM` | Libera a memória e encerra | — |

## 2. Organização do código

| Arquivo | Responsabilidade |
| --- | --- |
| `src/main.c` | Lê os comandos, valida os argumentos, chama os módulos e imprime as respostas. |
| `src/grafo.h` e `src/grafo.c` | Guardam as cidades e as estradas e executam Dijkstra, BFS e DFS. |
| `src/hash.h` e `src/hash.c` | Traduzem o nome da cidade para o índice do vértice. |
| `tests/` | Entradas e saídas esperadas, comparadas com `make teste`. |

O `main.c` usa a hash para transformar nomes em índices e passa esses índices ao grafo. Os algoritmos devolvem índices e distâncias, e o `main.c` usa os nomes guardados no grafo para ordenar e imprimir o resultado.

## 3. Estruturas de dados

### 3.1 Grafo

O mapa é um grafo **não direcionado** (toda estrada é de mão dupla) e **ponderado** (cada estrada tem uma distância em km). Ele é guardado em uma `struct` com um vetor de nomes e uma matriz de adjacência:

```c
#define MAX_CIDADES 50
#define MAX_NOME 51   /* 50 caracteres + '\0' */

typedef struct {
    int  num_cidades;
    char nomes[MAX_CIDADES][MAX_NOME];
    int  distancia[MAX_CIDADES][MAX_CIDADES];
} Grafo;
```

Cada cidade recebe um índice na ordem em que é cadastrada. `distancia[a][b]` guarda os km da estrada entre `a` e `b`, e `0` significa que não existe estrada. Como a estrada é de mão dupla, `distancia[a][b] == distancia[b][a]`, ou seja, a matriz é simétrica. Trecho da matriz do exemplo oficial:

```
               0 Campinas  1 Jundiai  2 Sao_Paulo  3 Santos
0 Campinas          0          40         105          0
1 Jundiai          40           0          60          0
2 Sao_Paulo       105          60           0         75
3 Santos            0           0          75          0
```

### 3.2 Por que matriz de adjacência

- **Tamanho pequeno e fixo.** Com no máximo 50 cidades, a matriz tem 50 × 50 = 2 500 inteiros, cerca de 10 KB. É pouca memória e não precisa de `malloc`.
- **Consulta em tempo constante.** Saber se existe estrada entre `a` e `b` é ler `distancia[a][b]`: O(1).
- **Código simples.** Inserir uma estrada são duas atribuições. Percorrer os vizinhos é percorrer uma linha da matriz.
- **Custo aceitável.** Percorrer uma linha custa O(V), então os algoritmos ficam em O(V²). Com V ≤ 50, são no máximo 2 500 passos.

Uma lista de adjacência economizaria memória em mapas grandes com poucas estradas, mas exigiria alocação dinâmica e não traria ganho perceptível para 50 cidades.

### 3.3 Tabela hash

A tabela hash traduz o nome da cidade para o índice do vértice sem percorrer todas as cidades. Ela tem **53 posições fixas** (um número primo) e trata colisões por **encadeamento separado**: cada posição aponta para uma lista encadeada de nós.

```c
typedef struct No {
    char nome[MAX_NOME];
    int  indice;          /* índice da cidade no grafo */
    struct No *proximo;
} No;

No *tabela[53];
```

A posição é calculada pela função **djb2**, com `unsigned int`:

```
hash = 5381
para cada letra c do nome:  hash = hash * 33 + c
posicao = hash % 53
```

**Exemplo de colisão.** Campinas e Salvador caem na mesma posição, 14. Os dois nós ficam na mesma lista, e a busca compara os nomes até achar o certo:

```
tabela[13] -> NULL
tabela[14] -> [ Campinas | 0 | * ] -> [ Salvador | 1 | * ] -> NULL
tabela[15] -> NULL
tabela[16] -> [ Recife | 2 | * ] -> NULL
```

Com no máximo 50 cidades em 53 posições, o fator de carga é menor que 1, e as listas ficam curtas. A busca custa **O(1) em média**. No pior caso, se todos os nomes colidissem, custaria O(n).

## 4. Comandos e algoritmos

### 4.1 CIDADE, ESTRADA e VIZINHOS

- **CIDADE** valida o nome (1 a 50 caracteres, só letras, números e `_`), recusa duplicatas e o cadastro além de 50 cidades. Em seguida, guarda o nome no próximo índice livre e o insere na hash.
- **ESTRADA** encontra os dois índices pela hash e grava a distância nas duas posições da matriz. Ela recusa cidade inexistente, distância não positiva e estrada de uma cidade para ela mesma.
- **VIZINHOS** percorre a linha da cidade na matriz (O(V)) e ordena os vizinhos por nome com **ordenação por inserção** (O(k²), com k vizinhos).

### 4.2 ROTA — Dijkstra

O comando `ROTA` usa o **algoritmo de Dijkstra** na versão simples, sem heap, com três vetores:

- `distancia[i]`: menor distância conhecida da origem até `i` (`-1` enquanto não alcançada);
- `visitada[i]`: indica que a distância de `i` já é definitiva;
- `anterior[i]`: cidade que vem antes de `i` no menor caminho.

A cada passo, o algoritmo:

1. procura no vetor a cidade não visitada com a menor distância e a marca como visitada;
2. para cada vizinho, verifica se passar pela cidade atual encurta o caminho e, se encurtar, atualiza `distancia` e `anterior`. Esse passo se chama relaxamento.

O laço termina quando o destino é visitado ou quando não sobra cidade alcançável. Nesse segundo caso, o programa imprime `SEM ROTA`. Para mostrar o caminho, o programa sai do destino e segue `anterior` até chegar à origem, e depois inverte a sequência.

**Exemplo.** Em `ROTA Limeira Santos`, o caminho Campinas → Jundiaí → São Paulo (40 + 60 = 100 km) é menor que a estrada direta Campinas → São Paulo (105 km). Por isso o resultado é `Limeira -> Campinas -> Jundiai -> Sao_Paulo -> Santos (230 km)`.

**Complexidade.** São até V passos. Em cada um, encontrar o mínimo custa O(V) e relaxar a linha da matriz custa O(V). O total é **O(V²)**. A reconstrução do caminho custa O(V).

### 4.3 ALCANCE — BFS

O comando `ALCANCE` faz uma **busca em largura (BFS)** a partir da origem, com uma **fila própria**:

1. marca a origem como visitada e a coloca na fila;
2. enquanto a fila não estiver vazia, retira uma cidade e percorre sua linha na matriz;
3. todo vizinho ainda não visitado é marcado e colocado na fila.

Ao final, as cidades visitadas, exceto a origem, são ordenadas por nome e impressas. No exemplo, `ALCANCE Santos` lista as seis cidades da região de Santos.

**Complexidade.** Cada cidade entra na fila no máximo uma vez, e para cada uma a linha da matriz é percorrida: **O(V²)**. A ordenação por inserção do resultado também custa O(V²) no pior caso.

### 4.4 REGIOES — DFS

O comando `REGIOES` encontra os **componentes conexos** do grafo com **busca em profundidade (DFS)**. Ele percorre as cidades em ordem e, a cada cidade ainda não visitada, inicia uma DFS. Tudo o que essa DFS alcançar forma uma região. Uma cidade sem estradas forma uma região sozinha.

Cada região tem suas cidades ordenadas por nome, e as regiões são ordenadas pela primeira cidade. No exemplo, o resultado são 2 regiões: o interior e o litoral paulista, e Paraty com Ubatuba.

**Complexidade.** Cada cidade é visitada uma única vez, e para cada uma a linha da matriz é percorrida: **O(V²)** para todas as regiões, mais a ordenação.

### 4.5 Resumo

| Comando | Algoritmo | Complexidade de tempo |
| --- | --- | --- |
| `CIDADE`, `HASH` | Hash djb2 com encadeamento | O(1) em média |
| `ESTRADA` | Hash + escrita na matriz | O(1) em média |
| `VIZINHOS` | Linha da matriz + inserção | O(V + k²) |
| `ROTA` | Dijkstra sem heap | O(V²) |
| `ALCANCE` | BFS com fila | O(V²) |
| `REGIOES` | DFS | O(V²) |

O espaço é dominado pela matriz: **O(V²)**.

## 5. Testes

O comando `make teste` roda cada `tests/entradaN.txt` e compara a saída com `tests/saidaN.txt`.

| Teste | O que verifica |
| --- | --- |
| 1 | Exemplo oficial do enunciado. |
| 2 | Colisão na hash (Campinas e Salvador na posição 14), cadastro duplicado e `HASH` de cidade inexistente. |
| 3 | Cidade isolada (Manaus), rota entre regiões diferentes (`SEM ROTA`) e escolha do caminho mais curto pelo Dijkstra. |

O programa também compila sem avisos com `gcc -std=c11 -Wall -Wextra -pedantic`.

## 6. Conclusão

O RotaBR usa cada conteúdo da disciplina em uma parte bem delimitada: o grafo em matriz de adjacência guarda o mapa, a tabela hash localiza as cidades pelo nome, a BFS e a DFS respondem a perguntas de alcance e conectividade, e o Dijkstra encontra a menor rota. Com no máximo 50 cidades, as versões simples desses algoritmos, todas O(V²), respondem instantaneamente e mantêm o código fácil de ler e de explicar.
