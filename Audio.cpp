#include "Audio.h"
#include <algorithm>

namespace {
struct Configuracion { const char* ruta; float velocidad; float inicio; float volumen; };
// Ajustes independientes: velocidad, segundo de inicio y volumen (0 a 1).
constexpr Configuracion config[] = {
    {"assets/musica/menu.mp3",       1.0f, 0.0f, 0.55f},
    {"assets/musica/puebla2077.mp3", 1.0f, 0.0f, 0.65f},
    {"assets/musica/puebla1400.mp3", 1.0f, 0.0f, 0.65f},
    {"assets/musica/cancun2026.mp3", 1.0f, 0.0f, 0.65f}
};
}

Audio::Audio() {
    InitAudioDevice();
    disponible = IsAudioDeviceReady();
    if (!disponible) return;
    for (int i = 0; i < 4; ++i) {
        if (!FileExists(config[i].ruta)) {
            TraceLog(LOG_WARNING, "Audio: falta %s", config[i].ruta);
            continue;
        }
        pistas[i] = LoadMusicStream(config[i].ruta);
        cargadas[i] = IsMusicValid(pistas[i]);
        if (cargadas[i]) pistas[i].looping = true;
    }
}

Audio::~Audio() {
    if (!disponible) return;
    if (actual >= 0 && cargadas[actual]) StopMusicStream(pistas[actual]);
    for (int i = 0; i < 4; ++i)
        if (cargadas[i]) UnloadMusicStream(pistas[i]);
    CloseAudioDevice();
}

void Audio::AlternarSilencio() { silencio = !silencio; }

void Audio::Actualizar(Pista pista, bool pausa) {
    if (!disponible) return;
    int siguiente = static_cast<int>(pista);
    if (actual != siguiente) {
        if (actual >= 0 && cargadas[actual]) StopMusicStream(pistas[actual]);
        actual = siguiente;
        if (cargadas[actual]) {
            SetMusicPitch(pistas[actual], config[actual].velocidad);
            SetMusicVolume(pistas[actual], silencio ? 0.0f : config[actual].volumen * (pausa ? 0.35f : 1.0f));
            PlayMusicStream(pistas[actual]);
            float inicio = config[actual].inicio;
            if (inicio > 0 && inicio < GetMusicTimeLength(pistas[actual]))
                SeekMusicStream(pistas[actual], inicio);
        }
    }
    if (!cargadas[actual]) return;
    SetMusicVolume(pistas[actual], silencio ? 0.0f : config[actual].volumen * (pausa ? 0.35f : 1.0f));
    UpdateMusicStream(pistas[actual]);
}
