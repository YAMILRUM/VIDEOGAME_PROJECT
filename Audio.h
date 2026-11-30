#ifndef AUDIO_H
#define AUDIO_H
#include "raylib.h"
#include <array>

class Audio {
public:
    enum class Pista { Menu, Puebla2077, Puebla1400, Cancun2026 };
    Audio();
    ~Audio();
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;
    void Actualizar(Pista pista, bool pausa);
    void AlternarSilencio();
    bool EstaSilenciado() const { return silencio; }
private:
    std::array<Music, 4> pistas{};
    std::array<bool, 4> cargadas{};
    int actual = -1;
    bool silencio = false;
    bool disponible = false;
};
#endif
