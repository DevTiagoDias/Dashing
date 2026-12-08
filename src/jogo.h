#ifndef JOGO_H
#define JOGO_H

/* Limites do mapa (R1 e Secao 5) */
#define MIN_LINHAS      6
#define MIN_COLUNAS     8
#define MAX_LINHAS      20
#define MAX_COLUNAS     40
#define TAM_MSG         128

/* Valores deterministicos dos eventos (Secao 1) */
#define BONUS_RECUPERACAO       5
#define DANO_ARMADILHA          3
#define BONUS_EVENTO_CRISTAL    1

/* Estados de resultado da partida */
#define EM_ANDAMENTO    0
#define VITORIA         1
#define DERROTA         2
#define DESISTENCIA     3

/* Caminho padrao do mapa */
#define MAPA_PADRAO     "mapas/mapa1.txt"

typedef struct {
    char mapa[MAX_LINHAS][MAX_COLUNAS];
    int linhas;
    int colunas;
    int linhaJ;
    int colunaJ;
    int energia;
    int energiaInicial;
    int minimoCristais;
    int totalCristaisMapa;
    int cristais;
    int turnos;
    char mensagem[TAM_MSG];
} Jogo;

#endif /* JOGO_H */