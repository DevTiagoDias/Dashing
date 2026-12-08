#include "jogo.h"
#include "render.h"

#include <raylib.h>

int esperarTecla(const Jogo *j) {
    while (!WindowShouldClose()) {
        BeginDrawing();
        desenharJogo(j);
        EndDrawing();

        int tecla = GetKeyPressed();
        if (tecla != 0) {
            return tecla;
        }
    }
    return KEY_Q;
}

int ehTeclaMovimento(int comando) {
    switch (comando) {
        case KEY_UP:
        case KEY_W:
        case 'w':
        case KEY_DOWN:
        case KEY_S:
        case 's':
        case KEY_LEFT:
        case KEY_A:
        case 'a':
        case KEY_RIGHT:
        case KEY_D:
        case 'd':
            return 1;
        default:
            return 0;
    }
}

void moverJogador(int *linha, int *coluna, int comando) {
    switch (comando) {
        case KEY_UP:
        case KEY_W:
        case 'w':
            (*linha)--;
            break;
        case KEY_DOWN:
        case KEY_S:
        case 's':
            (*linha)++;
            break;
        case KEY_LEFT:
        case KEY_A:
        case 'a':
            (*coluna)--;
            break;
        case KEY_RIGHT:
        case KEY_D:
        case 'd':
            (*coluna)++;
            break;
        default:
            break;
    }
}
int esperarAcaoFinal(const Jogo *j, int resultado, int pontuacao, const Ranking *ranking) {
    while (!WindowShouldClose()) {
        BeginDrawing();
        desenharFimDeJogo(j, resultado, pontuacao, ranking);
        EndDrawing();

        int tecla = GetKeyPressed();
        if (tecla == KEY_R || tecla == 'r') {
            return 1;
        }
        if (tecla == KEY_Q || tecla == 'q') {
            return 0;
        }
    }
    return 0;
}