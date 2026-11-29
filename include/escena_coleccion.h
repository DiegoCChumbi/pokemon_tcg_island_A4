#ifndef ESCENA_COLECCION_H
#define ESCENA_COLECCION_H

#include "progreso_jugador.h"

// Abre el visor del inventario de cartas del jugador
void abrir_inventario_cartas(const ProgresoJugador &progreso);

// Abre el inventario de mazos creados y el editor de cartas por mazo
void abrir_gestor_mazos(ProgresoJugador &progreso);

#endif // ESCENA_COLECCION_H
