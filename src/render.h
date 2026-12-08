#ifndef RENDER_H
#define RENDER_H

#include "jogo.h"

/* Calcula as dimensoes da janela a partir do mapa carregado (R16). */
int larguraJanela(const Jogo *j);
int alturaJanela(const Jogo *j);

/* Desenha o mapa, o jogador, o painel de status e a legenda textual. */
void desenharJogo(const Jogo *j);

#endif /* RENDER_H */