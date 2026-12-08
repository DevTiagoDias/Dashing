#include "mapa.h"
#include "jogador.h"

#include <stdio.h>
#include <string.h>

static int simboloValido(char c) {
    return (c == '#' || c == '.' || c == 'P' || c == 'C' ||
            c == 'R' || c == 'A' || c == 'E' || c == 'S');
}

/* Extensao (Secao 9): Flood Fill recursivo para garantir que a saida
 * e o minimo de cristais sao alcancaveis a partir da posicao inicial. */
static void floodFill(const Jogo *j, int lin, int col,
                      int visitado[MAX_LINHAS][MAX_COLUNAS],
                      int *achouSaida, int *cristaisAlcancaveis) {
    if (lin < 0 || lin >= j->linhas || col < 0 || col >= j->colunas) {
        return;
    }
    if (visitado[lin][col] || j->mapa[lin][col] == '#') {
        return;
    }

    visitado[lin][col] = 1;

    if (j->mapa[lin][col] == 'S') {
        *achouSaida = 1;
    } else if (j->mapa[lin][col] == 'C') {
        (*cristaisAlcancaveis)++;
    }

    floodFill(j, lin - 1, col, visitado, achouSaida, cristaisAlcancaveis);
    floodFill(j, lin + 1, col, visitado, achouSaida, cristaisAlcancaveis);
    floodFill(j, lin, col - 1, visitado, achouSaida, cristaisAlcancaveis);
    floodFill(j, lin, col + 1, visitado, achouSaida, cristaisAlcancaveis);
}

static int validarAlcancabilidade(Jogo *j) {
    int visitado[MAX_LINHAS][MAX_COLUNAS] = {{0}};
    int achouSaida = 0;
    int cristaisAlcancaveis = 0;

    floodFill(j, j->linhaJ, j->colunaJ, visitado, &achouSaida, &cristaisAlcancaveis);

    if (!achouSaida) {
        snprintf(j->mensagem, TAM_MSG,
                 "Mapa invalido: a saida (S) nao e alcancavel a partir de P");
        return 0;
    }
    if (cristaisAlcancaveis < j->minimoCristais) {
        snprintf(j->mensagem, TAM_MSG,
                 "Mapa invalido: apenas %d cristais alcancaveis (minimo exigido: %d)",
                 cristaisAlcancaveis, j->minimoCristais);
        return 0;
    }
    return 1;
}

int carregarMapa(const char *nomeArquivo, Jogo *j) {
    FILE *arq = fopen(nomeArquivo, "r");
    char buffer[MAX_COLUNAS + 32];
    int qtdP = 0;
    int qtdS = 0;
    int qtdC = 0;

    if (arq == NULL) {
        snprintf(j->mensagem, TAM_MSG, "Nao foi possivel abrir o arquivo '%s'", nomeArquivo);
        return 0;
    }

    /* Linha 1: dimensoes do mapa */
    if (fgets(buffer, sizeof(buffer), arq) == NULL ||
        sscanf(buffer, "%d %d", &j->linhas, &j->colunas) != 2) {
        snprintf(j->mensagem, TAM_MSG, "Cabecalho invalido na linha 1 (esperado: linhas colunas)");
        fclose(arq);
        return 0;
    }

    if (j->linhas < MIN_LINHAS || j->linhas > MAX_LINHAS ||
        j->colunas < MIN_COLUNAS || j->colunas > MAX_COLUNAS) {
        snprintf(j->mensagem, TAM_MSG,
                 "Dimensoes %dx%d fora do permitido (%dx%d ate %dx%d)",
                 j->linhas, j->colunas, MIN_LINHAS, MIN_COLUNAS, MAX_LINHAS, MAX_COLUNAS);
        fclose(arq);
        return 0;
    }

    /* Linha 2: energia inicial e minimo de cristais */
    if (fgets(buffer, sizeof(buffer), arq) == NULL ||
        sscanf(buffer, "%d %d", &j->energia, &j->minimoCristais) != 2) {
        snprintf(j->mensagem, TAM_MSG, "Cabecalho invalido na linha 2 (esperado: energia cristais)");
        fclose(arq);
        return 0;
    }

    if (j->energia <= 0 || j->minimoCristais < 0) {
        snprintf(j->mensagem, TAM_MSG,
                 "Energia (%d) deve ser positiva e minimo de cristais (%d) nao negativo",
                 j->energia, j->minimoCristais);
        fclose(arq);
        return 0;
    }
    j->energiaInicial = j->energia;

    /* Leitura das linhas da matriz */
    for (int i = 0; i < j->linhas; i++) {
        if (fgets(buffer, sizeof(buffer), arq) == NULL) {
            snprintf(j->mensagem, TAM_MSG,
                     "Arquivo incompleto: esperadas %d linhas de mapa, encontradas %d",
                     j->linhas, i);
            fclose(arq);
            return 0;
        }

        buffer[strcspn(buffer, "\r\n")] = '\0';

        if ((int)strlen(buffer) != j->colunas) {
            snprintf(j->mensagem, TAM_MSG,
                     "Linha %d do mapa tem %zu colunas (esperado: %d)",
                     i + 3, strlen(buffer), j->colunas);
            fclose(arq);
            return 0;
        }

        for (int k = 0; k < j->colunas; k++) {
            char c = buffer[k];
            if (!simboloValido(c)) {
                snprintf(j->mensagem, TAM_MSG,
                         "Simbolo desconhecido '%c' na linha %d, coluna %d",
                         c, i + 3, k + 1);
                fclose(arq);
                return 0;
            }

            if (c == 'P') {
                qtdP++;
                j->linhaJ = i;
                j->colunaJ = k;
                j->mapa[i][k] = '.';
            } else {
                if (c == 'S') qtdS++;
                if (c == 'C') qtdC++;
                j->mapa[i][k] = c;
            }
        }
    }

    fclose(arq);

    if (qtdP != 1) {
        snprintf(j->mensagem, TAM_MSG, "Mapa deve conter exatamente um 'P' (encontrados: %d)", qtdP);
        return 0;
    }
    if (qtdS != 1) {
        snprintf(j->mensagem, TAM_MSG, "Mapa deve conter exatamente um 'S' (encontrados: %d)", qtdS);
        return 0;
    }
    if (j->minimoCristais > qtdC) {
        snprintf(j->mensagem, TAM_MSG,
                 "Minimo de cristais (%d) maior que o total disponivel no mapa (%d)",
                 j->minimoCristais, qtdC);
        return 0;
    }

    j->totalCristaisMapa = qtdC;

    if (!validarAlcancabilidade(j)) {
        return 0;
    }

    return 1;
}

int movimentoValido(Jogo *j, int comando) {
    int novaLinha = j->linhaJ;
    int novaColuna = j->colunaJ;

    if (!ehTeclaMovimento(comando)) {
        snprintf(j->mensagem, TAM_MSG, "Comando invalido! Use Setas ou WASD (Q para desistir).");
        return 0;
    }

    moverJogador(&novaLinha, &novaColuna, comando);

    if (novaLinha < 0 || novaLinha >= j->linhas ||
        novaColuna < 0 || novaColuna >= j->colunas) {
        snprintf(j->mensagem, TAM_MSG, "Movimento invalido: limite do mapa atingido!");
        return 0;
    }

    if (j->mapa[novaLinha][novaColuna] == '#') {
        snprintf(j->mensagem, TAM_MSG, "Movimento bloqueado por obstaculo (#)!");
        return 0;
    }

    return 1;
}