#ifndef OBJETO_H
#define OBJETO_H
#include "raylib.h"

class Objeto {
public:
    virtual void Dibujar() const = 0;
    virtual bool Colisiona(Rectangle jugador) const = 0;
    virtual ~Objeto() = default;
};
#endif
