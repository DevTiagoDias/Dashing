#ifndef RANKING_H
#define RANKING_H

#include "jogo.h"

#define MAX_RANKING      5
#define TAM_NOME_MAPA    64
#define ARQUIVO_RANKING  "ranking.txt"

typedef struct {
    char mapa[TAM_NOME_MAPA];
    int pontos;
    int turnos;
    int energia;
    int cristais;
} RegistroRanking;

typedef struct {
    RegistroRanking itens[MAX_RANKING];
    int quantidade;
} Ranking;

/* Calcula a pontuacao final da partida conforme o resultado. */
int calcularPontuacao(const Jogo *j, int resultado);

/* Carrega o Top 5 do disco (se o arquivo nao existir, inicia vazio). */
void carregarRanking(const char *nomeArquivo, Ranking *r);

/* Insere uma vitoria no Top 5 ordenado (maior pontuacao, menor turno).
 * Retorna 1 se entrou no ranking, 0 caso contrario. */
int registrarPontuacao(Ranking *r, const char *caminhoMapa, int pontos, const Jogo *j);

/* Salva o Top 5 atualizado no arquivo de texto. */
void salvarRanking(const char *nomeArquivo, const Ranking *r);

#endif /* RANKING_H */