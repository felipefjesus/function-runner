#ifndef PONTUACAO_H
#define PONTUACAO_H

// Resumo da pontuacao obtida ao concluir uma fase (Cartao 13)
typedef struct {
    int pontos_tempo;
    int bonus_tentativas;
    int penalidades;
    int total;
    char rank;
} ResultadoFase;

// Calcula a pontuacao: (Tempo Restante * 100) + Bonus de Tentativas - Penalidades
ResultadoFase calcular_pontuacao_fase(float tempo_restante, float tempo_limite, int tentativas, int projecoes);

// Classifica a pontuacao final da fase em Rank S, A, B ou C
char calcular_rank(int pontuacao, float tempo_limite);

#endif
