#ifndef ENUMERACIONES_H
#define ENUMERACIONES_H

#include "bn_common.h"

enum Tipo1 : uint8_t {
    ESPALDA = 0,
    NORMAL_C,
    NORMAL_C_H,
    V,
    V_H,
    VSTAR,
    VSTAR_H,
    VMAX,
    VMAX_H,
    NO_POKEMON,
    ENERGIAS_BASICA
};

enum Tipo2 : uint8_t {
    GRATIS = 0,
    NORMAL,
    AGUA,
    DRAGON,
    ELECTRICO,
    FUEGO,
    LUCHA,
    METAL,
    PLANTA,
    PSIQUICO,
    SINIESTRO
};

enum Tipo2_no_pokemon : uint8_t {
    OBJETO = 1,
    PARTIDARIO,
    ESTADIO
};

enum A_quien : uint8_t {
    JUGADOR = 0,
    OPONENTE = 1
};

enum Direcciones : uint8_t {
    ARRIBA = 1,
    ABAJO,
    DERECHA,
    IZQUIERDA
};

enum Condicion : uint8_t {
    DE_MANO = 0,
    DE_JUEGO_J,
    DE_JUEGO_O
};

enum Estados_especiales : uint8_t {
    NINGUNO = 0,
    CONFUNDIDO,
    DORMIDO,
    ENVENENADO,
    PARALIZADO,
    QUEMADO
};

enum Arquetipo : uint8_t {
    ARQ_NINGUNO = 0,
    ARQ_GOLPE_FUSION,
    ARQ_GOLPE_TODOS // Cuenta como Golpe Fusion, Brusco y Fluido
};

enum IdCarta : uint8_t {
    CARTA_NINGUNA = 0,
    MEW_V,
    MEW_VMAX,
    GENESECT_V,
    MELOETTA,
    DEOXYS,
    ORICORIO,
    PASE_COMBATE_VIP,
    ORDENES_DE_JEFES,
    CINTURON_ELECCION,
    CRAMOBOT,
    BRILLO_DE_CAMILA,
    CUERDA_HUIDA,
    CRISTAL_NIEBLA,
    VIEJO_CEMENTERIO,
    CARAMELO_ENERGETICO,
    CAMBIO,
    ULTRA_BALL,
    ENERGIA_PSIQUICA,

    TOTAL_CARTAS
};

#endif // ENUMERACIONES_H
