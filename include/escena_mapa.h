#ifndef ESCENA_MAPA_H
#define ESCENA_MAPA_H

#include "bn_random.h"
#include "progreso_jugador.h"

// Bucle principal de la sala 2D (Overworld) con movimiento estilo Pokémon GBA
void ejecutar_escena_mapa(ProgresoJugador &progreso, bn::random &random);

#endif // ESCENA_MAPA_H
