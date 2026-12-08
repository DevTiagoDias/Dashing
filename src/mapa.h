#ifndef MAPA_H
#define MAPA_H

#include "jogo.h"

/* Carrega o arquivo de mapa para a struct Jogo. Retorna 1 se OK, 0 em caso de erro. */
int carregarMapa(const char *nomeArquivo, Jogo *j);

/* Verifica se o movimento na direcao do comando e valido.
 * Atualiza j->mensagem com o motivo caso seja invalido. */
int movimentoValido(Jogo *j, int comando);

#endif /* MAPA_H */