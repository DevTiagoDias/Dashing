#include "jogo.h"

#include <raylib.h>

int main(void) {
    InitWindow(640, 480, "Expedicao na Ilha dos Algoritmos");
    SetTargetFPS(30);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color){15, 23, 42, 255});
        DrawText("Expedicao na Ilha dos Algoritmos", 120, 210, 24, WHITE);
        DrawText("Janela inicializada com sucesso.", 180, 250, 18, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}