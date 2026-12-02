#include "pontuacao.h"

char calcular_rank(int pontuacao, float tempo_limite) {
    // Teto de referencia da fase (tempo integral + bonus de primeira tentativa)
    float maximo = tempo_limite * 100.0f + 1000.0f;
    if (maximo <= 0.0f) return 'C';

    float percentual = (float)pontuacao / maximo;
    if (percentual >= 0.75f) return 'S';
    if (percentual >= 0.55f) return 'A';
    if (percentual >= 0.35f) return 'B';
    return 'C';
}

ResultadoFase calcular_pontuacao_fase(float tempo_restante, float tempo_limite, int tentativas, int projecoes) {
    ResultadoFase r;

    if (tempo_restante < 0.0f) tempo_restante = 0.0f;
    if (tentativas < 1) tentativas = 1;
    if (projecoes < 1) projecoes = 1;

    r.pontos_tempo = (int)(tempo_restante * 100.0f);

    // Bonus por concluir a fase em poucas tentativas
    if (tentativas == 1) {
        r.bonus_tentativas = 1000;
    } else if (tentativas == 2) {
        r.bonus_tentativas = 500;
    } else {
        r.bonus_tentativas = 0;
    }

    // Penalidades por tentativas extras e por reprojetar a curva varias vezes
    int pen_tentativas = (tentativas - 1) * 250;
    int pen_projecoes = (projecoes - 1) * 100;
    r.penalidades = pen_tentativas + pen_projecoes;

    r.total = r.pontos_tempo + r.bonus_tentativas - r.penalidades;
    if (r.total < 0) r.total = 0;

    r.rank = calcular_rank(r.total, tempo_limite);
    return r;
}
