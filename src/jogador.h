#ifndef JOGADOR_H
#define JOGADOR_H

#include "jogo.h"
#include "ranking.h"

/* Redesenha a tela a cada quadro ate uma tecla ser pressionada (Anexo B).
 * Se a janela for fechada pelo X, retorna KEY_Q. */
int esperarTecla(const Jogo *j);

/* Exibe a tela de fim de jogo e ranking ate o jogador escolher [R] (1) ou [Q] (0). */
int esperarAcaoFinal(const Jogo *j, int resultado, int pontuacao, const Ranking *ranking);

/* Retorna 1 se a tecla corresponde a uma direcao valida (Setas ou WASD). */
int ehTeclaMovimento(int comando);

/* Atualiza a posicao (linha, coluna) conforme o comando de direcao. */
void moverJogador(int *linha, int *coluna, int comando);

#endif /* JOGADOR_H */