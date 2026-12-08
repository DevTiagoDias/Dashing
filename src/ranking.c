#include "ranking.h"

#include <stdio.h>
#include <string.h>

static void extrairNomeMapa(const char *caminho, char *destino, size_t tam) {
    const char *barra = strrchr(caminho, '/');
    const char *contraBarra = strrchr(caminho, '\\');
    const char *inicio = caminho;

    if (barra != NULL && barra + 1 > inicio) {
        inicio = barra + 1;
    }
    if (contraBarra != NULL && contraBarra + 1 > inicio) {
        inicio = contraBarra + 1;
    }

    snprintf(destino, tam, "%s", inicio);
}

static int melhorQue(const RegistroRanking *a, const RegistroRanking *b) {
    if (a->pontos != b->pontos) {
        return a->pontos > b->pontos;
    }
    return a->turnos < b->turnos;
}

int calcularPontuacao(const Jogo *j, int resultado) {
    if (resultado == VITORIA) {
        int pts = 500 + (j->cristais * 100) + (j->energia * 15) - (j->turnos * 5);
        return (pts > 0) ? pts : 0;
    }
    return j->cristais * 50;
}

void carregarRanking(const char *nomeArquivo, Ranking *r) {
    FILE *arq = fopen(nomeArquivo, "r");
    char linha[160];

    r->quantidade = 0;
    if (arq == NULL) {
        return;
    }

    while (r->quantidade < MAX_RANKING && fgets(linha, sizeof(linha), arq) != NULL) {
        RegistroRanking reg;
        if (sscanf(linha, "%63s %d %d %d %d",
                   reg.mapa, &reg.pontos, &reg.turnos, &reg.energia, &reg.cristais) == 5) {
            r->itens[r->quantidade] = reg;
            r->quantidade++;
        }
    }

    fclose(arq);
}

int registrarPontuacao(Ranking *r, const char *caminhoMapa, int pontos, const Jogo *j) {
    RegistroRanking novo;
    extrairNomeMapa(caminhoMapa, novo.mapa, sizeof(novo.mapa));
    novo.pontos = pontos;
    novo.turnos = j->turnos;
    novo.energia = j->energia;
    novo.cristais = j->cristais;

    int pos = r->quantidade;
    for (int i = 0; i < r->quantidade; i++) {
        if (melhorQue(&novo, &r->itens[i])) {
            pos = i;
            break;
        }
    }

    if (pos >= MAX_RANKING) {
        return 0;
    }

    int limite = (r->quantidade < MAX_RANKING) ? r->quantidade : (MAX_RANKING - 1);
    for (int i = limite; i > pos; i--) {
        r->itens[i] = r->itens[i - 1];
    }

    r->itens[pos] = novo;
    if (r->quantidade < MAX_RANKING) {
        r->quantidade++;
    }

    return 1;
}

void salvarRanking(const char *nomeArquivo, const Ranking *r) {
    FILE *arq = fopen(nomeArquivo, "w");
    if (arq == NULL) {
        return;
    }

    for (int i = 0; i < r->quantidade; i++) {
        const RegistroRanking *reg = &r->itens[i];
        fprintf(arq, "%s %d %d %d %d\n",
                reg->mapa, reg->pontos, reg->turnos, reg->energia, reg->cristais);
    }

    fclose(arq);
}