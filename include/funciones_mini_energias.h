#ifndef FUNCIONES_MINI_ENERGIAS_H
#define FUNCIONES_MINI_ENERGIAS_H

#include "bn_fixed.h"
#include "bn_sprite_ptr.h"
#include "bn_vector.h"
#include "enumeraciones.h"

bn::sprite_ptr crear_mini_energia(uint8_t tipo, bn::fixed x, bn::fixed y);

void dibuja_mini_energia(int n, bn::fixed x, bn::fixed y,
                         bn::ivector<bn::sprite_ptr> &imagenes);

#endif // FUNCIONES_MINI_ENERGIAS_H
