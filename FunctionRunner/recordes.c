#include "recordes.h"
#include <stdio.h>

static int peso_rank(char rank) {
    switch (rank) {
        case 'S': return 4;
        case 'A': return 3;
        case 'B': return 2;
        case 'C': return 1;
        default:  return 0;
    }
}

void inicializar_recordes_padrao(DadosRecordes* dados) {
    for (int i = 0; i < NUM_FASES; i++) {
        dados->fases[i].melhor_pontuacao = 0;
        dados->fases[i].melhor_tempo = 0.0f;
        dados->fases[i].melhor_rank = '-';
        dados->fases[i].concluida = false;
    }
}

void carregar_recordes(DadosRecordes* dados) {
    inicializar_recordes_padrao(dados);

    FILE* arquivo = fopen(ARQUIVO_HISCORES, "rb");
    if (!arquivo) {
        return; // Primeira execucao: mantem valores padrao
    }

    DadosRecordes lidos;
    size_t quantidade = fread(&lidos, sizeof(DadosRecordes), 1, arquivo);
    fclose(arquivo);

    if (quantidade == 1) {
        *dados = lidos;
    }
}

void salvar_recordes(const DadosRecordes* dados) {
    FILE* arquivo = fopen(ARQUIVO_HISCORES, "wb");
    if (!arquivo) {
        return;
    }

    fwrite(dados, sizeof(DadosRecordes), 1, arquivo);
    fclose(arquivo);
}

bool registrar_recorde(DadosRecordes* dados, int fase, int pontuacao, float tempo_gasto, char rank) {
    if (fase < 0 || fase >= NUM_FASES) return false;
    if (tempo_gasto < 0.0f) tempo_gasto = 0.0f;

    RecordeFase* rec = &dados->fases[fase];
    bool mudou = false;
    bool novo_recorde = false;

    if (!rec->concluida) {
        rec->concluida = true;
        rec->melhor_pontuacao = pontuacao;
        rec->melhor_tempo = tempo_gasto;
        rec->melhor_rank = rank;
        mudou = true;
        novo_recorde = true;
    } else {
        if (pontuacao > rec->melhor_pontuacao) {
            rec->melhor_pontuacao = pontuacao;
            mudou = true;
            novo_recorde = true;
        }
        if (tempo_gasto < rec->melhor_tempo) {
            rec->melhor_tempo = tempo_gasto;
            mudou = true;
        }
        if (peso_rank(rank) > peso_rank(rec->melhor_rank)) {
            rec->melhor_rank = rank;
            mudou = true;
        }
    }

    if (mudou) {
        salvar_recordes(dados);
    }

    return novo_recorde;
}

int pontuacao_total_recordes(const DadosRecordes* dados) {
    int soma = 0;
    for (int i = 0; i < NUM_FASES; i++) {
        if (dados->fases[i].concluida) {
            soma += dados->fases[i].melhor_pontuacao;
        }
    }
    return soma;
}

int fases_concluidas_recordes(const DadosRecordes* dados) {
    int total = 0;
    for (int i = 0; i < NUM_FASES; i++) {
        if (dados->fases[i].concluida) {
            total++;
        }
    }
    return total;
}
