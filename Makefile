# Makefile do RotaBR
#
# Comandos:
#   make         compila o programa (gera ./rotabr)
#   make teste   compila e compara a saida com os arquivos de tests/
#   make limpar  apaga o executavel

# Compilador e opcoes (as mesmas do COMPILAR.txt)
CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic

# Todos os arquivos .c da pasta src entram na compilacao.
# Assim, quando criarmos hash.c e grafo.c, nao precisa mexer aqui.
FONTES = $(wildcard src/*.c)
CABECALHOS = $(wildcard src/*.h)

EXECUTAVEL = rotabr

$(EXECUTAVEL): $(FONTES) $(CABECALHOS)
	$(CC) $(CFLAGS) $(FONTES) -o $(EXECUTAVEL)

# Para cada tests/entradaN.txt, roda o programa e compara com tests/saidaN.txt.
# Se a saida for diferente, o diff mostra as linhas que nao bateram.
teste: $(EXECUTAVEL)
	@for entrada in tests/entrada*.txt; do \
		saida=$$(echo $$entrada | sed 's/entrada/saida/'); \
		if ./$(EXECUTAVEL) < $$entrada | diff -u $$saida - ; then \
			echo "OK     $$entrada"; \
		else \
			echo "FALHOU $$entrada"; \
		fi; \
	done

limpar:
	rm -f $(EXECUTAVEL) $(EXECUTAVEL).exe

.PHONY: teste limpar
