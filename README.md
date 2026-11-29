# RotaBR

Projeto final de Estrutura de Dados de ChaMatteCoder e Kauã. O RotaBR modela um mapa de cidades e estradas e responde a consultas pelo terminal. A implementação usa C e sua biblioteca padrão.

## Compilar e executar

Na raiz do repositório, com GCC disponível:

```sh
gcc -std=c11 -Wall -Wextra -pedantic src/main.c src/grafo.c -o rotabr
```

Ou, com `make` instalado:

```sh
make          # compila e gera ./rotabr
make teste    # compara a saida com tests/saidaN.txt
make limpar   # apaga o executavel
```

Execute `./rotabr` no Linux ou no Git Bash, ou `.\rotabr.exe` no PowerShell. Digite `FIM` para encerrar. A base já lê a entrada padrão linha por linha. As consultas e os cadastros serão implementados nas issues.

## Projeto e testes

- [Estrutura planejada](docs/ESTRUTURA.md)
- [Comando de compilação](COMPILAR.txt)
- [Entrada](tests/entrada1.txt) e [saída esperada](tests/saida1.txt) do exemplo do enunciado
- [Issues](https://github.com/ChaMatteCoder/rotabr/issues)
