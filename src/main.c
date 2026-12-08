#include "jogo.h"
#include "mapa.h"
#include "jogador.h"
#include "render.h"

#include <raylib.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    const char *arquivoMapa = (argc >= 2) ? argv[1] : MAPA_PADRAO;
    Jogo jogo;

    if (!carregarMapa(arquivoMapa, &jogo)) {
        printf("Erro ao carregar %s: %s.\n", arquivoMapa, jogo.mensagem);
        return 1;
    }

    jogo.cristais = 0;
    jogo.turnos = 0;
    jogo.mensagem[0] = '\0';

    InitWindow(larguraJanela(&jogo), alturaJanela(&jogo), "Expedicao na Ilha dos Algoritmos");
    SetExitKey(KEY_NULL);
    SetTargetFPS(30);

    int rodando = 1;
    while (rodando) {
        int comando = esperarTecla(&jogo);
        jogo.mensagem[0] = '\0';

        if (comando == KEY_Q || comando == 'q') {
            rodando = 0;
        } else if (movimentoValido(&jogo, comando)) {
            moverJogador(&jogo.linhaJ, &jogo.colunaJ, comando);
            jogo.energia--;
            jogo.turnos++;

            if (jogo.energia <= 0) {
                rodando = 0;
            }
        }
    }

    CloseWindow();
    return 0;
}