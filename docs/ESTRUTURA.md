# Estrutura planejada do RotaBR

## Organização do código

| Arquivo | Responsabilidade |
| --- | --- |
| `src/main.c` | Ler comandos de `stdin`, validar argumentos, chamar os módulos e formatar a saída. |
| `src/hash.h` e `src/hash.c` | Inserir e buscar o índice de uma cidade pelo nome, calcular a posição com `djb2` e liberar as listas. |
| `src/grafo.h` e `src/grafo.c` | Guardar as cidades e as estradas, consultar vizinhos e executar BFS, DFS e Dijkstra. |
| `tests/` | Manter entradas e saídas esperadas para comparar com a execução. |

`main.c` traduz os nomes em índices pela tabela hash e passa esses índices ao grafo. Os algoritmos devolvem índices e distâncias. A camada de comandos usa os nomes armazenados no grafo para ordenar e imprimir os resultados. Cada módulo cuida da própria estrutura de dados.

## Representação dos dados

- **Grafo.** Até 50 cidades em um vetor e uma matriz de adjacência de `50 × 50`. O peso positivo representa quilômetros e `0` representa a ausência de estrada. Para uma estrada de mão dupla, os valores em `[a][b]` e `[b][a]` são iguais. A matriz tem tamanho previsível e permite consultar uma ligação em tempo constante.
- **Hash.** 53 posições fixas com encadeamento separado. Cada nó guarda um nome, o índice correspondente e um ponteiro para o próximo nó. A posição é `djb2(nome) % 53`, usando `unsigned int`, conforme o enunciado. A comparação de nomes acontece na lista da posição calculada.
- **Nomes.** Até 50 caracteres, sem espaços nem acentos. Reserve um caractere adicional para o terminador `\0`. Exemplo de entrada com nome composto `Sao_Paulo`.

## Consultas

| Comando | Comportamento |
| --- | --- |
| `CIDADE` | Cadastra a cidade e insere seu nome na hash. Rejeita cadastro duplicado. |
| `ESTRADA` | Resolve os dois nomes via hash e cadastra a ligação de mão dupla com peso positivo. |
| `HASH` | Mostra a posição do nome cadastrado na tabela. |
| `VIZINHOS` | Lista as ligações diretas, com peso, em ordem alfabética. |
| `ALCANCE` | Usa BFS com fila própria. Imprime as cidades alcançáveis em ordem alfabética, excluindo a origem. |
| `REGIOES` | Usa DFS para identificar componentes conexos, incluindo cidades isoladas. Ordena as cidades de cada componente e depois os componentes pela primeira cidade. |
| `ROTA` | Usa Dijkstra sem heap e reconstrói o caminho com um vetor de predecessores. Imprime `SEM ROTA` se o destino for inalcançável. |
| `FIM` | Libera os recursos da tabela hash e encerra. |

Com a matriz, BFS, DFS para todos os componentes e Dijkstra simples levam `O(V²)` no pior caso, onde `V` é o número de cidades. A ordenação para exibição é uma etapa à parte. O armazenamento da matriz também é `O(V²)`.

## Entregas

| Data de 2026 | Resultado esperado |
| --- | --- |
| 24/11 | Hash, cadastro e consulta de vizinhos integrados. |
| 27/11 | BFS, DFS e Dijkstra integrados à linha de comando. |
| 28/11 | Compilação limpa com GCC, exemplo oficial comparado, dois testes próprios e relatório de 2 a 4 páginas. |
| 01/12 | Ensaio da apresentação de 10 minutos com participação dos dois integrantes. |
| 02/12 | Apresentação em aula e entrega até as 21h. |

Cada tarefa tem uma issue com responsável e critérios de conclusão. Trabalhem em branches por issue e usem PRs curtos para revisão cruzada. Usem `Closes #n` na descrição do PR quando ele cumprir todos os critérios da issue.

## Extra para a apresentação

Depois de validar a entrega em C, uma página local pode desenhar o mapa de exemplo e destacar o caminho devolvido pelo executável. A ideia é usar a entrada e a saída do programa para mostrar Dijkstra funcionando. A compilação e a execução pelo terminal continuam independentes da página.
