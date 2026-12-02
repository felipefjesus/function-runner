#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include <allegro5/allegro_audio.h>

// Gerenciamento central de musica de fundo e efeitos sonoros (Cartao 15)
typedef struct {
    bool disponivel;
    bool mudo;
    ALLEGRO_AUDIO_STREAM* musica;
    ALLEGRO_SAMPLE* sfx_pulo;
    ALLEGRO_SAMPLE* sfx_bipe;
    ALLEGRO_SAMPLE* sfx_confirmar;
    ALLEGRO_SAMPLE* sfx_vitoria;
    ALLEGRO_SAMPLE* sfx_gameover;
} SistemaAudio;

// Inicializa o add-on de audio do Allegro, carrega a musica em loop e os .wav
void inicializar_audio(SistemaAudio* a);

// Libera todos os samples, o stream de musica e encerra o sistema de audio
void liberar_audio(SistemaAudio* a);

// Liga ou desliga o som do jogo (atalho tecla M)
void alternar_mudo_audio(SistemaAudio* a);

// Disparos dos efeitos sonoros leves (.wav)
void tocar_som_pulo(const SistemaAudio* a);
void tocar_som_bipe(const SistemaAudio* a);
void tocar_som_confirmar(const SistemaAudio* a);
void tocar_som_vitoria(const SistemaAudio* a);
void tocar_som_gameover(const SistemaAudio* a);

#endif
