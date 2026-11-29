# Testes do RotaBR

Cada teste é um par de arquivos: `entradaN.txt` (comandos) e `saidaN.txt` (saída esperada).
Para rodar todos e comparar automaticamente:

```sh
make teste
```

| Teste | O que verifica |
| --- | --- |
| 1 | Exemplo oficial do enunciado: os oito comandos no mapa de São Paulo. |
| 2 | **Colisão na hash e cadastro duplicado.** Campinas e Salvador caem na mesma posição (14) e cada uma continua sendo encontrada. Recadastrar Campinas e Salvador gera erro. `HASH` de uma cidade não cadastrada gera erro. |
| 3 | **Cidade isolada e rota entre regiões.** Manaus não tem estradas: não tem vizinhos, não tem rota e forma sozinha uma região. Não existe rota entre o Paraná e o Rio Grande do Sul. O Dijkstra escolhe Curitiba → Londrina → Maringá (480 km) em vez de passar por Cascavel (830 km). |

## Como as posições da hash foram calculadas

`djb2(nome) % 53`, com `unsigned int`: começa em `5381` e, para cada letra, faz `hash = hash * 33 + letra`.

| Cidade | Posição |
| --- | --- |
| Campinas | 14 |
| Salvador | 14 |
| Recife | 16 |
