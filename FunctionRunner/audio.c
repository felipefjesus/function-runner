#include "audio.h"
#include <allegro5/allegro_acodec.h>
#include <string.h>

static void tocar_sample_seguro(const SistemaAudio* a, ALLEGRO_SAMPLE* som, float volume) {
    if (!a || !a->disponivel || a->mudo || !som) {
        return;
    }
    al_play_sample(som, volume, 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
}

void inicializar_audio(SistemaAudio* a) {
    memset(a, 0, sizeof(*a));

    if (!al_install_audio()) {
        return;
    }
    if (!al_init_acodec_addon()) {
        al_uninstall_audio();
        return;
    }
    if (!al_reserve_samples(8)) {
        al_uninstall_audio();
        return;
    }

    a->disponivel = true;
    a->mudo = false;

    // Musica tema carregada como stream para consumir pouca memoria RAM
    a->musica = al_load_audio_stream("assets/audio/musica_tema.wav", 4, 2048);
    if (a->musica) {
        al_set_audio_stream_playmode(a->musica, ALLEGRO_PLAYMODE_LOOP);
        al_set_audio_stream_gain(a->musica, 0.35f);
        al_attach_audio_stream_to_mixer(a->musica, al_get_default_mixer());
    }

    // Efeitos sonoros leves (.wav)
    a->sfx_pulo      = al_load_sample("assets/audio/pulo.wav");
    a->sfx_bipe      = al_load_sample("assets/audio/bipe.wav");
    a->sfx_confirmar = al_load_sample("assets/audio/confirmar.wav");
    a->sfx_vitoria   = al_load_sample("assets/audio/vitoria.wav");
    a->sfx_gameover  = al_load_sample("assets/audio/gameover.wav");
}

void liberar_audio(SistemaAudio* a) {
    if (!a) return;

    if (a->musica) {
        al_set_audio_stream_playing(a->musica, false);
        al_destroy_audio_stream(a->musica);
        a->musica = NULL;
    }
    if (a->sfx_pulo) {
        al_destroy_sample(a->sfx_pulo);
        a->sfx_pulo = NULL;
    }
    if (a->sfx_bipe) {
        al_destroy_sample(a->sfx_bipe);
        a->sfx_bipe = NULL;
    }
    if (a->sfx_confirmar) {
        al_destroy_sample(a->sfx_confirmar);
        a->sfx_confirmar = NULL;
    }
    if (a->sfx_vitoria) {
        al_destroy_sample(a->sfx_vitoria);
        a->sfx_vitoria = NULL;
    }
    if (a->sfx_gameover) {
        al_destroy_sample(a->sfx_gameover);
        a->sfx_gameover = NULL;
    }

    if (a->disponivel) {
        al_uninstall_audio();
        a->disponivel = false;
    }
}

void alternar_mudo_audio(SistemaAudio* a) {
    if (!a || !a->disponivel) return;
    a->mudo = !a->mudo;
    if (a->musica) {
        al_set_audio_stream_playing(a->musica, !a->mudo);
    }
}

void tocar_som_pulo(const SistemaAudio* a) {
    tocar_sample_seguro(a, a ? a->sfx_pulo : NULL, 0.7f);
}

void tocar_som_bipe(const SistemaAudio* a) {
    tocar_sample_seguro(a, a ? a->sfx_bipe : NULL, 0.5f);
}

void tocar_som_confirmar(const SistemaAudio* a) {
    tocar_sample_seguro(a, a ? a->sfx_confirmar : NULL, 0.75f);
}

void tocar_som_vitoria(const SistemaAudio* a) {
    tocar_sample_seguro(a, a ? a->sfx_vitoria : NULL, 0.8f);
}

void tocar_som_gameover(const SistemaAudio* a) {
    tocar_sample_seguro(a, a ? a->sfx_gameover : NULL, 0.8f);
}
