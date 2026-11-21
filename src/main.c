#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char linha[256];
    char comando[16];

    while (fgets(linha, sizeof linha, stdin) != NULL) {
        if (sscanf(linha, "%15s", comando) != 1) {
            continue;
        }

        if (strcmp(comando, "FIM") == 0) {
            return EXIT_SUCCESS;
        }

        fprintf(stderr, "Comando ainda nao implementado: %s\n", comando);
    }

    return ferror(stdin) ? EXIT_FAILURE : EXIT_SUCCESS;
}
