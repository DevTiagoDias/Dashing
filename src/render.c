#include "render.h"

#include <raylib.h>

#define MARGEM          24
#define ALTURA_TOPO     56
#define ALTURA_PAINEL   130
#define LARGURA_MINIMA  660

static int tamanhoCasa(const Jogo *j) {
    if (j->linhas > 14 || j->colunas > 28) {
        return 26;
    }
    return 36;
}

int larguraJanela(const Jogo *j) {
    int larguraMapa = j->colunas * tamanhoCasa(j) + 2 * MARGEM;
    return (larguraMapa > LARGURA_MINIMA) ? larguraMapa : LARGURA_MINIMA;
}

int alturaJanela(const Jogo *j) {
    return ALTURA_TOPO + j->linhas * tamanhoCasa(j) + ALTURA_PAINEL + MARGEM;
}

static void desenharTextoCentralizado(const char *texto, int x, int y, int w, int h,
                                      int tamFonte, Color cor) {
    int tw = MeasureText(texto, tamFonte);
    DrawText(texto, x + (w - tw) / 2, y + (h - tamFonte) / 2, tamFonte, cor);
}

static void desenharCelula(char simbolo, int x, int y, int tam, int saidaLiberada) {
    Color corPiso = (Color){226, 232, 240, 255};
    Color corBorda = (Color){203, 213, 225, 255};

    DrawRectangle(x, y, tam, tam, corPiso);
    DrawRectangleLines(x, y, tam, tam, corBorda);

    int fonte = (tam >= 32) ? 20 : 16;

    switch (simbolo) {
        case '#':
            DrawRectangle(x + 1, y + 1, tam - 2, tam - 2, (Color){51, 65, 85, 255});
            DrawRectangleLines(x + 1, y + 1, tam - 2, tam - 2, (Color){30, 41, 59, 255});
            break;

        case 'C':
            DrawCircle(x + tam / 2, y + tam / 2, tam * 0.34f, GOLD);
            DrawCircleLines(x + tam / 2, y + tam / 2, tam * 0.34f, (Color){180, 120, 0, 255});
            desenharTextoCentralizado("C", x, y, tam, tam, fonte - 4, (Color){90, 50, 0, 255});
            break;

        case 'R':
            DrawRectangle(x + 3, y + 3, tam - 6, tam - 6, (Color){22, 163, 74, 255});
            desenharTextoCentralizado("+", x, y, tam, tam, fonte, WHITE);
            break;

        case 'A':
            DrawRectangle(x + 3, y + 3, tam - 6, tam - 6, (Color){220, 38, 38, 255});
            desenharTextoCentralizado("!", x, y, tam, tam, fonte, WHITE);
            break;

        case 'E':
            DrawRectangle(x + 3, y + 3, tam - 6, tam - 6, (Color){147, 51, 234, 255});
            desenharTextoCentralizado("?", x, y, tam, tam, fonte, WHITE);
            break;

        case 'S': {
            Color corSaida = saidaLiberada ? (Color){14, 165, 233, 255}
                                           : (Color){37, 99, 235, 255};
            DrawRectangle(x + 2, y + 2, tam - 4, tam - 4, corSaida);
            DrawRectangleLines(x + 2, y + 2, tam - 4, tam - 4, WHITE);
            desenharTextoCentralizado("S", x, y, tam, tam, fonte, WHITE);
            break;
        }

        default:
            break;
    }
}

void desenharJogo(const Jogo *j) {
    int larg = GetScreenWidth();
    int tam = tamanhoCasa(j);
    int offsetX = (larg - j->colunas * tam) / 2;
    int offsetY = ALTURA_TOPO;
    int saidaLiberada = (j->cristais >= j->minimoCristais);

    ClearBackground((Color){15, 23, 42, 255});

    /* Cabecalho */
    DrawText("EXPEDICAO NA ILHA DOS ALGORITMOS", MARGEM, 16, 22, (Color){248, 250, 252, 255});
    DrawText("Setas/WASD: Mover  |  Q: Desistir", larg - 300, 20, 16, (Color){148, 163, 184, 255});

    /* Matriz do mapa */
    for (int i = 0; i < j->linhas; i++) {
        for (int k = 0; k < j->colunas; k++) {
            int px = offsetX + k * tam;
            int py = offsetY + i * tam;
            desenharCelula(j->mapa[i][k], px, py, tam, saidaLiberada);
        }
    }

    /* Jogador desenhado por cima da matriz sem alterar o simbolo guardado */
    int jx = offsetX + j->colunaJ * tam;
    int jy = offsetY + j->linhaJ * tam;
    int fonteP = (tam >= 32) ? 20 : 16;
    DrawRectangle(jx + 4, jy + 4, tam - 8, tam - 8, (Color){219, 39, 119, 255});
    DrawRectangleLines(jx + 4, jy + 4, tam - 8, tam - 8, WHITE);
    desenharTextoCentralizado("P", jx, jy, tam, tam, fonteP, WHITE);

    /* Painel inferior de status, mensagens e legenda */
    int painelY = offsetY + j->linhas * tam + 14;
    DrawRectangle(MARGEM, painelY, larg - 2 * MARGEM, ALTURA_PAINEL - 10, (Color){30, 41, 59, 255});
    DrawRectangleLines(MARGEM, painelY, larg - 2 * MARGEM, ALTURA_PAINEL - 10, (Color){71, 85, 105, 255});

    Color corEnergia = (j->energia <= 5) ? (Color){248, 113, 113, 255}
                                         : (Color){74, 222, 128, 255};
    Color corCristal = saidaLiberada ? GOLD : (Color){226, 232, 240, 255};

    DrawText(TextFormat("Energia: %d", j->energia), MARGEM + 16, painelY + 14, 20, corEnergia);
    DrawText(TextFormat("Cristais: %d / %d", j->cristais, j->minimoCristais),
             MARGEM + 190, painelY + 14, 20, corCristal);
    DrawText(TextFormat("Turnos: %d", j->turnos), MARGEM + 410, painelY + 14, 20, (Color){226, 232, 240, 255});

    const char *msgExibir = (j->mensagem[0] != '\0')
                            ? j->mensagem
                            : "Explore a ilha, colete os cristais e alcance a saida (S).";
    DrawText(msgExibir, MARGEM + 16, painelY + 48, 17, (Color){253, 224, 71, 255});

    DrawText("Legenda: [P] Jogador  [C] Cristal  [+] Recup.(+5E)  [!] Armadilha(-3E)  [?] Reliquia(+1C)  [S] Saida",
             MARGEM + 16, painelY + 84, 13, (Color){148, 163, 184, 255});
}
void desenharFimDeJogo(const Jogo *j, int resultado, int pontuacao, const Ranking *ranking) {
    desenharJogo(j);

    int larg = GetScreenWidth();
    int alt = GetScreenHeight();

    /* Pelicula escura sobre o mapa */
    DrawRectangle(0, 0, larg, alt, (Color){15, 23, 42, 210});

    int cardW = 500;
    int cardH = 370;
    int cardX = (larg - cardW) / 2;
    int cardY = (alt - cardH) / 2;

    const char *titulo = "FIM DE JOGO";
    const char *subtitulo = j->mensagem;
    Color corDestaque = (Color){148, 163, 184, 255};

    if (resultado == VITORIA) {
        titulo = "VITORIA!";
        corDestaque = (Color){74, 222, 128, 255};
    } else if (resultado == DERROTA) {
        titulo = "DERROTA";
        corDestaque = (Color){248, 113, 113, 255};
    } else if (resultado == DESISTENCIA) {
        titulo = "EXPEDICAO ABANDONADA";
        subtitulo = "Voce desistiu da expedicao.";
        corDestaque = (Color){250, 204, 21, 255};
    }

    DrawRectangle(cardX, cardY, cardW, cardH, (Color){30, 41, 59, 255});
    DrawRectangleLines(cardX, cardY, cardW, cardH, corDestaque);

    desenharTextoCentralizado(titulo, cardX, cardY + 14, cardW, 32, 28, corDestaque);
    desenharTextoCentralizado(subtitulo, cardX + 16, cardY + 50, cardW - 32, 20, 15,
                              (Color){226, 232, 240, 255});

    DrawLine(cardX + 24, cardY + 78, cardX + cardW - 24, cardY + 78,
             (Color){71, 85, 105, 255});

    desenharTextoCentralizado(
        TextFormat("Turnos: %d   |   Energia: %d   |   Cristais: %d/%d",
                   j->turnos, j->energia, j->cristais, j->minimoCristais),
        cardX, cardY + 86, cardW, 24, 17, WHITE);

    desenharTextoCentralizado(
        TextFormat("Pontuacao da partida: %d pts", pontuacao),
        cardX, cardY + 114, cardW, 26, 20, GOLD);

    DrawLine(cardX + 24, cardY + 146, cardX + cardW - 24, cardY + 146,
             (Color){71, 85, 105, 255});

    desenharTextoCentralizado("TOP 5 RANKING (VITORIAS)",
                              cardX, cardY + 154, cardW, 22, 15,
                              (Color){148, 163, 184, 255});

    if (ranking->quantidade == 0) {
        desenharTextoCentralizado("Nenhuma vitoria registrada ainda.",
                                  cardX, cardY + 210, cardW, 24, 15,
                                  (Color){148, 163, 184, 255});
    } else {
        for (int i = 0; i < ranking->quantidade; i++) {
            const RegistroRanking *reg = &ranking->itens[i];
            Color corLinha = (i == 0) ? GOLD : (Color){226, 232, 240, 255};
            DrawText(
                TextFormat("%d. %-12s %4d pts  (%dT | %dE | %dC)",
                           i + 1, reg->mapa, reg->pontos,
                           reg->turnos, reg->energia, reg->cristais),
                cardX + 36, cardY + 184 + i * 24, 15, corLinha);
        }
    }

    desenharTextoCentralizado("[R] Jogar novamente    |    [Q] Sair",
                              cardX, cardY + 324, cardW, 28, 18,
                              (Color){56, 189, 248, 255});
}