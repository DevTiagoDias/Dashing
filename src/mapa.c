#include "mapa.h"

#include <stdio.h>
#include <string.h>

int carregarMapa(const char *nomeArquivo, Jogo *j) {
    FILE *arq = fopen(nomeArquivo, "r");
    char buffer[MAX_COLUNAS + 32];

    if (arq == NULL) {
        snprintf(j->mensagem, TAM_MSG, "Nao foi possivel abrir '%s'", nomeArquivo);
        return 0;
    }

    if (fgets(buffer, sizeof(buffer), arq) == NULL ||
        sscanf(buffer, "%d %d", &j->linhas, &j->colunas) != 2) {
        snprintf(j->mensagem, TAM_MSG, "Erro ao ler dimensoes do mapa");
        fclose(arq);
        return 0;
    }

    if (j->linhas < MIN_LINHAS || j->linhas > MAX_LINHAS ||
        j->colunas < MIN_COLUNAS || j->colunas > MAX_COLUNAS) {
        snprintf(j->mensagem, TAM_MSG, "Dimensoes do mapa fora do limite permitido");
        fclose(arq);
        return 0;
    }

    if (fgets(buffer, sizeof(buffer), arq) == NULL ||
        sscanf(buffer, "%d %d", &j->energia, &j->minimoCristais) != 2) {
        snprintf(j->mensagem, TAM_MSG, "Erro ao ler energia e minimo de cristais");
        fclose(arq);
        return 0;
    }

    for (int i = 0; i < j->linhas; i++) {
        if (fgets(buffer, sizeof(buffer), arq) == NULL) {
            snprintf(j->mensagem, TAM_MSG, "Arquivo de mapa incompleto");
            fclose(arq);
            return 0;
        }

        buffer[strcspn(buffer, "\r\n")] = '\0';

        if ((int)strlen(buffer) != j->colunas) {
            snprintf(j->mensagem, TAM_MSG, "Linha %d com tamanho diferente do esperado", i + 3);
            fclose(arq);
            return 0;
        }

        for (int k = 0; k < j->colunas; k++) {
            char c = buffer[k];
            if (c == 'P') {
                j->linhaJ = i;
                j->colunaJ = k;
                j->mapa[i][k] = '.';
            } else {
                j->mapa[i][k] = c;
            }
        }
    }

    fclose(arq);
    return 1;
}
