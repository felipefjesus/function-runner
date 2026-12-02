#ifndef RECORDES_H
#define RECORDES_H

#include <stdbool.h>
#include "configuracao.h"

#define ARQUIVO_HISCORES "hiscores.dat"

// Recorde salvo de uma fase especifica (Cartao 14)
typedef struct {
    int melhor_pontuacao;
    float melhor_tempo; // Menor tempo gasto (em segundos) para concluir a fase
    char melhor_rank;   // 'S', 'A', 'B', 'C' ou '-'
    bool concluida;
} RecordeFase;

// Conjunto completo dos recordes das 4 fases salvo em disco
typedef struct {
    RecordeFase fases[NUM_FASES];
} DadosRecordes;

// Preenche a estrutura com valores padrao quando ainda nao existe arquivo salvo
void inicializar_recordes_padrao(DadosRecordes* dados);

// Le hiscores.dat no inicio do jogo com fread (ou usa valores padrao)
void carregar_recordes(DadosRecordes* dados);

// Grava os recordes em disco usando fopen("hiscores.dat", "wb") e fwrite
void salvar_recordes(const DadosRecordes* dados);

// Atualiza o recorde da fase se houve melhora e salva em disco
bool registrar_recorde(DadosRecordes* dados, int fase, int pontuacao, float tempo_gasto, char rank);

// Funcoes auxiliares para exibicao nos menus
int pontuacao_total_recordes(const DadosRecordes* dados);
int fases_concluidas_recordes(const DadosRecordes* dados);

#endif
