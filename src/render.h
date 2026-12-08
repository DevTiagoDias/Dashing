#ifndef RENDER_H
#define RENDER_H

#include "jogo.h"
#include "ranking.h"

/* Calcula as dimensoes da janela a partir do mapa carregado (R16). */
int larguraJanela(const Jogo *j);
int alturaJanela(const Jogo *j);

/* Desenha o mapa, o jogador, o painel de status e a legenda textual. */
void desenharJogo(const Jogo *j);

/* Desenha o resumo final da partida e o Top 5 sobre o mapa. */
void desenharFimDeJogo(const Jogo *j, int resultado, int pontuacao, const Ranking *ranking);

#endif /* RENDER_H */