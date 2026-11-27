#ifndef FUNCIONES_CARTAS_H
#define FUNCIONES_CARTAS_H

#include "bn_fixed_point.h"
#include "bn_sprite_ptr.h"
#include "enumeraciones.h"

// Crea el sprite pequeno de una carta para la mano o el tablero
bn::sprite_ptr crear_sprite_carta(IdCarta id, bn::fixed x, bn::fixed y,
                                  bool boca_abajo = false);
bn::sprite_ptr crear_sprite_carta_tipos(uint8_t tipo1, uint8_t tipo2,
                                        bn::fixed x, bn::fixed y);

#endif // FUNCIONES_CARTAS_H
