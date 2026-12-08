#ifndef EVENTOS_H
#define EVENTOS_H

#include "jogo.h"

/* Processa o efeito da casa onde o jogador pisou (C, R, A, E, S)
 * e retorna o estado da partida: EM_ANDAMENTO, VITORIA ou DERROTA. */
int processarCasa(Jogo *j);

#endif /* EVENTOS_H */