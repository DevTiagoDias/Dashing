#include "render.h"

#include <raylib.h>

#define MARGEM          24
#define ALTURA_TOPO     48
#define ALTURA_PAINEL   124
#define LARGURA_MIN     800
#define ALTURA_MIN      520

static int tamanhoCasa(const Jogo *j) {
    if (j->linhas <= 12 && j->colunas <= 20) {
        return 36;
    }
    if (j->linhas <= 16 && j->colunas <= 30) {
        return 28;
    }
    return 24;
}

static void desenharTextoCentralizado(const char *texto, int x, int y,
                                      int larg, int alt, int tamFonte, Color cor) {
    int largTexto = MeasureText(texto, tamFonte);
    int posX = x + (larg - largTexto) / 2;
    int posY = y + (alt - tamFonte) / 2;
    DrawText(texto, posX, posY, tamFonte, cor);
}

int larguraJanela(const Jogo *j) {
    int casa = tamanhoCasa(j);
    int larg = j->colunas * casa + 2 * MARGEM;
    return (larg > LARGURA_MIN) ? larg : LARGURA_MIN;
}

int alturaJanela(const Jogo *j) {
    int casa = tamanhoCasa(j);
    int alt = ALTURA_TOPO + j->linhas * casa + ALTURA_PAINEL + 2 * MARGEM;
    return (alt > ALTURA_MIN) ? alt : ALTURA_MIN;
}

void desenharJogo(const Jogo *j) {
    int casa = tamanhoCasa(j);
    int largTela = GetScreenWidth();
    int largMapa = j->colunas * casa;
    int altMapa = j->linhas * casa;

    int offsetX = (largTela - largMapa) / 2;
    int offsetY = ALTURA_TOPO + 8;

    ClearBackground((Color){15, 23, 42, 255});

    /* Cabecalho superior sem sobreposicao */
    DrawText("EXPEDICAO NA ILHA DOS ALGORITMOS", MARGEM, 16, 20, WHITE);
    const char *controles = "Setas/WASD: Mover  |  Q: Desistir";
    int largControles = MeasureText(controles, 15);
    DrawText(controles, largTela - MARGEM - largControles, 19, 15, (Color){148, 163, 184, 255});

    /* Matriz do mapa */
    for (int i = 0; i < j->linhas; i++) {
        for (int k = 0; k < j->colunas; k++) {
            int x = offsetX + k * casa;
            int y = offsetY + i * casa;
            char c = j->mapa[i][k];

            DrawRectangle(x, y, casa - 1, casa - 1, (Color){226, 232, 240, 255});

            switch (c) {
                case '#':
                    DrawRectangle(x, y, casa - 1, casa - 1, (Color){51, 65, 85, 255});
                    break;
                case 'C':
                    DrawCircle(x + casa / 2, y + casa / 2, casa * 0.34f, GOLD);
                    DrawCircleLines(x + casa / 2, y + casa / 2, casa * 0.34f, ORANGE);
                    desenharTextoCentralizado("C", x, y, casa, casa, casa / 2 - 2, BLACK);
                    break;
                case 'R':
                    DrawRectangle(x + 2, y + 2, casa - 5, casa - 5, (Color){22, 163, 74, 255});
                    desenharTextoCentralizado("+", x, y, casa, casa, casa / 2 + 2, WHITE);
                    break;
                case 'A':
                    DrawRectangle(x + 2, y + 2, casa - 5, casa - 5, (Color){220, 38, 38, 255});
                    desenharTextoCentralizado("!", x, y, casa, casa, casa / 2 + 2, WHITE);
                    break;
                case 'E':
                    DrawRectangle(x + 2, y + 2, casa - 5, casa - 5, (Color){147, 51, 234, 255});
                    desenharTextoCentralizado("?", x, y, casa, casa, casa / 2 + 2, WHITE);
                    break;
                case 'S': {
                    Color corSaida = (j->cristais >= j->minimoCristais)
                                         ? (Color){22, 163, 74, 255}
                                         : (Color){37, 99, 235, 255};
                    DrawRectangle(x + 2, y + 2, casa - 5, casa - 5, corSaida);
                    desenharTextoCentralizado("S", x, y, casa, casa, casa / 2 + 2, WHITE);
                    break;
                }
                default:
                    break;
            }
        }
    }

    /* Jogador desenhado por cima da matriz */
    int jx = offsetX + j->colunaJ * casa;
    int jy = offsetY + j->linhaJ * casa;
    DrawRectangle(jx + 2, jy + 2, casa - 5, casa - 5, (Color){219, 39, 119, 255});
    desenharTextoCentralizado("P", jx, jy, casa, casa, casa / 2 + 2, WHITE);

    /* Caixa do painel inferior */
    int boxX = MARGEM;
    int boxY = offsetY + altMapa + 16;
    int boxW = largTela - 2 * MARGEM;
    int boxH = ALTURA_PAINEL - 12;

    DrawRectangle(boxX, boxY, boxW, boxH, (Color){22, 30, 46, 255});
    DrawRectangleLines(boxX, boxY, boxW, boxH, (Color){71, 85, 105, 255});

    Color corEnergia = (j->energia <= 5) ? (Color){248, 113, 113, 255}
                                         : (Color){74, 222, 128, 255};

    DrawText(TextFormat("Energia: %d", j->energia), boxX + 16, boxY + 12, 20, corEnergia);
    DrawText(TextFormat("Cristais: %d / %d", j->cristais, j->minimoCristais),
             boxX + boxW / 3 + 10, boxY + 12, 20, WHITE);
    DrawText(TextFormat("Turnos: %d", j->turnos),
             boxX + (boxW * 2) / 3 + 30, boxY + 12, 20, WHITE);

    const char *msg = (j->mensagem[0] != '\0')
                          ? j->mensagem
                          : "Use Setas ou WASD para explorar a ilha.";
    DrawText(msg, boxX + 16, boxY + 46, 16, (Color){250, 204, 21, 255});

    DrawText("Legenda: [P] Jogador  [C] Cristal  [+] Recup.(+5E)  [!] Armadilha(-3E)  [?] Reliquia(+1C)  [S] Saida",
             boxX + 16, boxY + 78, 13, (Color){148, 163, 184, 255});
}

void desenharFimDeJogo(const Jogo *j, int resultado, int pontuacao, const Ranking *ranking) {
    desenharJogo(j);

    int larg = GetScreenWidth();
    int alt = GetScreenHeight();

    DrawRectangle(0, 0, larg, alt, (Color){15, 23, 42, 215});

    int cardW = 540;
    int cardH = 380;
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

    desenharTextoCentralizado(titulo, cardX, cardY + 16, cardW, 32, 28, corDestaque);
    desenharTextoCentralizado(subtitulo, cardX + 16, cardY + 52, cardW - 32, 22, 15,
                              (Color){226, 232, 240, 255});

    DrawLine(cardX + 24, cardY + 82, cardX + cardW - 24, cardY + 82,
             (Color){71, 85, 105, 255});

    desenharTextoCentralizado(
        TextFormat("Turnos: %d   |   Energia: %d   |   Cristais: %d/%d",
                   j->turnos, j->energia, j->cristais, j->minimoCristais),
        cardX, cardY + 90, cardW, 24, 17, WHITE);

    desenharTextoCentralizado(
        TextFormat("Pontuacao da partida: %d pts", pontuacao),
        cardX, cardY + 120, cardW, 26, 20, GOLD);

    DrawLine(cardX + 24, cardY + 154, cardX + cardW - 24, cardY + 154,
             (Color){71, 85, 105, 255});

    desenharTextoCentralizado("TOP 5 RANKING (VITORIAS)",
                              cardX, cardY + 162, cardW, 22, 15,
                              (Color){148, 163, 184, 255});

    if (ranking->quantidade == 0) {
        desenharTextoCentralizado("Nenhuma vitoria registrada ainda.",
                                  cardX, cardY + 220, cardW, 24, 15,
                                  (Color){148, 163, 184, 255});
    } else {
        for (int i = 0; i < ranking->quantidade; i++) {
            const RegistroRanking *reg = &ranking->itens[i];
            Color corLinha = (i == 0) ? GOLD : (Color){226, 232, 240, 255};
            DrawText(
                TextFormat("%d. %-12s %4d pts  (%dT | %dE | %dC)",
                           i + 1, reg->mapa, reg->pontos,
                           reg->turnos, reg->energia, reg->cristais),
                cardX + 48, cardY + 192 + i * 24, 15, corLinha);
        }
    }

    desenharTextoCentralizado("[R] Jogar novamente    |    [Q] Sair",
                              cardX, cardY + 332, cardW, 28, 18,
                              (Color){56, 189, 248, 255});
}