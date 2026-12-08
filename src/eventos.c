#include "eventos.h"

#include <stdio.h>

int processarCasa(Jogo *j) {
    char *casa = &j->mapa[j->linhaJ][j->colunaJ];

    switch (*casa) {
        case 'C':
            j->cristais++;
            *casa = '.';
            if (j->cristais == j->minimoCristais) {
                snprintf(j->mensagem, TAM_MSG,
                         "Cristal coletado (%d/%d)! A saida (S) foi liberada!",
                         j->cristais, j->minimoCristais);
            } else {
                snprintf(j->mensagem, TAM_MSG,
                         "Cristal coletado! Total: %d / %d.",
                         j->cristais, j->minimoCristais);
            }
            break;

        case 'R':
            j->energia += BONUS_RECUPERACAO;
            *casa = '.';
            snprintf(j->mensagem, TAM_MSG,
                     "Ponto de recuperacao! +%d de energia.",
                     BONUS_RECUPERACAO);
            break;

        case 'A':
            j->energia -= DANO_ARMADILHA;
            if (j->energia < 0) {
                j->energia = 0;
            }
            *casa = '.';
            snprintf(j->mensagem, TAM_MSG,
                     "Armadilha ativada! -%d de energia.",
                     DANO_ARMADILHA);
            break;

        case 'E':
            j->cristais += BONUS_EVENTO_CRISTAL;
            *casa = '.';
            if (j->cristais >= j->minimoCristais) {
                snprintf(j->mensagem, TAM_MSG,
                         "Reliquia encontrada! +%d cristal. Saida (S) liberada!",
                         BONUS_EVENTO_CRISTAL);
            } else {
                snprintf(j->mensagem, TAM_MSG,
                         "Reliquia encontrada! +%d cristal (%d/%d).",
                         BONUS_EVENTO_CRISTAL, j->cristais, j->minimoCristais);
            }
            break;

        case 'S':
            if (j->cristais >= j->minimoCristais) {
                snprintf(j->mensagem, TAM_MSG,
                         "Voce alcancou a saida com os cristais necessarios!");
                return VITORIA;
            } else {
                int faltam = j->minimoCristais - j->cristais;
                snprintf(j->mensagem, TAM_MSG,
                         "Saida bloqueada! Faltam %d cristal(is) para escapar.",
                         faltam);
            }
            break;

        default:
            break;
    }

    if (j->energia <= 0) {
        snprintf(j->mensagem, TAM_MSG, "Sua energia acabou antes de alcancar a saida!");
        return DERROTA;
    }

    return EM_ANDAMENTO;
}