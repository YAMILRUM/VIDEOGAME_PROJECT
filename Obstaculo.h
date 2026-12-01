#ifndef OBSTACULO_H
#define OBSTACULO_H
#include "Objeto.h"

class Obstaculo : public Objeto {
private:
    Rectangle area;

public:
    Obstaculo(float x, float y,
              float ancho, float alto);

    void Dibujar() const override;
    bool Colisiona(Rectangle jugador) const override;
};
#endif
