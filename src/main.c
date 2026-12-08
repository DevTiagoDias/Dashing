#include "jogo.h"
#include "mapa.h"
#include "jogador.h"
#include "eventos.h"
#include "ranking.h"
#include "render.h"

#include <raylib.h>
#include <stdio.h>

static void reiniciarEstado(Jogo *j) {
    j->cristais = 0;
    j->turnos = 0;
    j->mensagem[0] = '\0';
}

int main(int argc, char *argv[]) {
    const char *arquivoMapa = (argc >= 2) ? argv[1] : MAPA_PADRAO;
    Jogo jogo;
    Ranking ranking;

    if (!carregarMapa(arquivoMapa, &jogo)) {
        printf("Erro ao carregar %s: %s.\n", arquivoMapa, jogo.mensagem);
        return 1;
    }

    carregarRanking(ARQUIVO_RANKING, &ranking);

    InitWindow(larguraJanela(&jogo), alturaJanela(&jogo), "Expedicao na Ilha dos Algoritmos");
    SetExitKey(KEY_NULL);
    SetTargetFPS(30);

    int jogarNovamente = 1;
    while (jogarNovamente) {
        reiniciarEstado(&jogo);
        int resultado = EM_ANDAMENTO;

        while (resultado == EM_ANDAMENTO) {
            int comando = esperarTecla(&jogo);
            jogo.mensagem[0] = '\0';

            if (comando == KEY_Q || comando == 'q') {
                resultado = DESISTENCIA;
            } else if (movimentoValido(&jogo, comando)) {
                moverJogador(&jogo.linhaJ, &jogo.colunaJ, comando);
                jogo.energia--;
                jogo.turnos++;
                resultado = processarCasa(&jogo);
            }
        }

        int pontuacao = calcularPontuacao(&jogo, resultado);
        if (resultado == VITORIA) {
            if (registrarPontuacao(&ranking, arquivoMapa, pontuacao, &jogo)) {
                salvarRanking(ARQUIVO_RANKING, &ranking);
            }
        }

        jogarNovamente = esperarAcaoFinal(&jogo, resultado, pontuacao, &ranking);

        if (jogarNovamente && !carregarMapa(arquivoMapa, &jogo)) {
            printf("Erro ao recarregar %s: %s.\n", arquivoMapa, jogo.mensagem);
            break;
        }
    }

    CloseWindow();
    return 0;
}