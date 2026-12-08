#ifndef JOGADOR_H
#define JOGADOR_H

#include "jogo.h"

/* Redesenha a tela a cada quadro ate uma tecla ser pressionada (Anexo B).
 * Se a janela for fechada pelo X, retorna KEY_Q. */
int esperarTecla(const Jogo *j);

/* Retorna 1 se a tecla corresponde a uma direcao valida (Setas ou WASD). */
int ehTeclaMovimento(int comando);

/* Atualiza a posicao (linha, coluna) conforme o comando de direcao. */
void moverJogador(int *linha, int *coluna, int comando);

#endif /* JOGADOR_H */