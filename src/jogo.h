#ifndef JOGO_H
#define JOGO_H

#define MIN_LINHAS      6
#define MIN_COLUNAS     8
#define MAX_LINHAS      20
#define MAX_COLUNAS     40
#define TAM_MSG         128

#define MAPA_PADRAO     "mapas/mapa1.txt"

typedef struct {
    char mapa[MAX_LINHAS][MAX_COLUNAS];
    int linhas;
    int colunas;
    int linhaJ;
    int colunaJ;
    int energia;
    int minimoCristais;
    int cristais;
    int turnos;
    char mensagem[TAM_MSG];
} Jogo;

#endif /* JOGO_H */