#include "base_datos_cartas.h"
#include "funciones_combate.h"
#include "bn_random.h"

// Sprites de arte de cada carta (en ROM)
#include "bn_sprite_items_mew_v.h"
#include "bn_sprite_items_mew_vmax.h"
#include "bn_sprite_items_genesect_v.h"
#include "bn_sprite_items_meloetta.h"
#include "bn_sprite_items_deoxys.h"
#include "bn_sprite_items_oricorio.h"
#include "bn_sprite_items_pase_de_combate_vip.h"
#include "bn_sprite_items_ordenes_de_jefes.h"
#include "bn_sprite_items_cinturon_eleccion.h"
#include "bn_sprite_items_cramobot.h"
#include "bn_sprite_items_brillo_de_camila.h"
#include "bn_sprite_items_cuerda_huida.h"
#include "bn_sprite_items_cristal_niebla.h"
#include "bn_sprite_items_viejo_cementerio.h"
#include "bn_sprite_items_caramelo_energetico.h"
#include "bn_sprite_items_cambio.h"
#include "bn_sprite_items_ultra_ball.h"

namespace {

// Todos estos arreglos son constexpr: el compilador los graba en la sección .rodata de la ROM (0 bytes de RAM)

constexpr const char* TEXTO_VACIO[] = {
    " "
};

constexpr const char* TEXTO_MEW_V[] = {
    "    Mezcla de Energía",
    "Busca en tu baraja 1",
    "carta de Energía y",
    "únela a 1 de tus Pokémon",
    "Golpe Fusión. Después,",
    "baraja las cartas de tu",
    "baraja.",
    "---",
    "    Salto Psíquico  70",
    "Puedes poner este",
    "Pokémon y todas las",
    "cartas unidas a él en tu",
    "baraja y barajar todas",
    "las cartas."
};

constexpr const char* TEXTO_MEW_VMAX[] = {
    "  Golpe Fusión Cruzado",
    "Elige 1 de los ataques",
    "de tus Pokémon Golpe",
    "Fusión en Banca y úsalo",
    "para este ataque.",
    "---",
    "   Maximilagro     130",
    "El daño de este ataque",
    "no se ve afectado por",
    "ningún efecto en el",
    "Pokémon Activo de tu",
    "rival."
};

constexpr const char* TEXTO_GENESECT_V[] = {
    "HAB: Sistema de Golpe",
    "     Fusión",
    "Una vez durante tu turno,",
    "puedes robar cartas hasta",
    "que tengas tantas cartas",
    "en tu mano como Pokémon",
    "Golpe Fusión tengas en",
    "juego.",
    "---",
    "     Tecno Shock  210",
    "Durante tu próximo turno,",
    "este Pokémon no puede",
    "atacar."
};

constexpr const char* TEXTO_MELOETTA[] = {
    "    Eco Melodioso  x70",
    "Este ataque hace 70",
    "puntos de daño por cada",
    "Energía Golpe Fusión",
    "unida a todos tus",
    "Pokémon."
};

constexpr const char* TEXTO_DEOXYS[] = {
    "    Impulso Fotónico 80+",
    "Si este Pokémon tiene",
    "alguna Energía Golpe",
    "Fusión unida a él, este",
    "ataque hace 80 de daño",
    "más."
};

constexpr const char* TEXTO_ORICORIO[] = {
    "HAB: Lección de Fervor",
    "Los ataques de los",
    "Pokémon de tu rival",
    "hacen 20 puntos de",
    "daño menos a todos",
    "tus Pokémon Golpe",
    "Fusión. No puedes",
    "aplicar más de 1",
    "habilidad Lección de",
    "Fervor a la vez.",
    "---",
    "    Gotas Brillantes  50",
    "Pon 5 contadores de daño",
    "en el Pokémon Activo",
    "de tu rival."
};

constexpr const char* TEXTO_PASE_VIP[] = {
    "Puedes jugar esta carta",
    "solo durante tu primer",
    "turno.",
    " ",
    "Busca en tu baraja hasta",
    "2 Pokémon Básicos y",
    "ponlos en tu Banca.",
    "Después, baraja las",
    "cartas de tu baraja."
};

constexpr const char* TEXTO_ORDENES_JEFES[] = {
    "Cambia 1 de los Pokémon",
    "en Banca de tu rival",
    "por su Pokémon Activo."
};

constexpr const char* TEXTO_CINTURON_ELECCION[] = {
    "Los ataques del Pokémon",
    "al que esté unida esta",
    "carta hacen 30 puntos de",
    "daño más al Pokémon V",
    "Activo de tu rival."
};

constexpr const char* TEXTO_CRAMOBOT[] = {
    "Puedes usar esta carta",
    "solo si descartas otra",
    "carta de Objeto de tu",
    "mano.",
    " ",
    "Lanza 1 moneda. Si sale",
    "cara, busca en tu baraja",
    "1 carta y ponla en tu",
    "mano. Después, baraja",
    "tu baraja."
};

constexpr const char* TEXTO_BRILLO_CAMILA[] = {
    "Escoge hasta 2 Pokémon",
    "Golpe Fusión. Para cada",
    "uno de esos Pokémon,",
    "busca en tu baraja 1",
    "carta de Energía y",
    "únela a ese Pokémon.",
    "Después, baraja las",
    "cartas de tu baraja."
};

constexpr const char* TEXTO_CUERDA_HUIDA[] = {
    "Cada jugador cambia a",
    "su Pokémon Activo por 1",
    "de sus Pokémon en Banca.",
    "(Tu rival lo cambia",
    "primero)."
};

constexpr const char* TEXTO_CRISTAL_NIEBLA[] = {
    "Busca en tu baraja 1",
    "carta de Energía",
    "Psíquica o 1 Pokémon",
    "Psíquico Básico y ponlo",
    "en tu mano. Después,",
    "baraja tu baraja."
};

constexpr const char* TEXTO_VIEJO_CEMENTERIO[] = {
    "Cada vez que algún",
    "jugador una 1 carta de",
    "Energía de su mano a 1",
    "de sus Pokémon no",
    "Psíquicos, pon 2",
    "contadores de daño",
    "en ese Pokémon."
};

constexpr const char* TEXTO_CARAMELO_ENERGETICO[] = {
    "Durante este turno,",
    "los ataques de tus",
    "Pokémon Golpe Fusión",
    "hacen 30 puntos de",
    "daño más al Pokémon",
    "Activo de tu rival."
};

constexpr const char* TEXTO_CAMBIO[] = {
    "Cambia 1 de tus",
    "Pokémon de la Banca",
    "por tu Pokémon",
    "Activo."
};

constexpr const char* TEXTO_ULTRA_BALL[] = {
    "Descarta 2 cartas de tu",
    "mano. Busca en tu baraja",
    "un Pokémon y ponlo en",
    "tu mano. Después,",
    "baraja las cartas de tu",
    "baraja."
};

constexpr const char* TEXTO_ENERGIA_PSIQUICA[] = {
    "Energía Psíquica",
    "Básica"
};

#define NUM_LINEAS(arr) (sizeof(arr) / sizeof((arr)[0]))

// ============================================================================
// EFECTOS DE CARTAS (Viven junto a la definicion de cada carta)
// ============================================================================

void efecto_mezcla_energia(EstadoJugador& atacante, EstadoJugador& /*defensor*/,
                           int slot_atacante, bn::random& random) {
    for(int i = 0; i < atacante.deck.size(); ++i) {
        if(obtener_info_carta(atacante.deck[i]).tipo1 == ENERGIAS_BASICA) {
            uint8_t tipo_e = obtener_info_carta(atacante.deck[i]).tipo2;
            atacante.deck.erase(atacante.deck.begin() + i);
            atacante.unir_energia_a_slot(slot_atacante, tipo_e);
            barajear_mazo(atacante.deck, random);
            return;
        }
    }
}

void efecto_eco_melodioso(ContextoAtaque& ctx) {
    ctx.danho = int16_t(70 * ctx.atacante.contar_energias_en_campo());
}

void efecto_impulso_fotonico(ContextoAtaque& ctx) {
    if(!ctx.atacante.campo[ctx.slot_atacante].obtener_energias().empty()) {
        ctx.danho += 80;
    }
}

void pasiva_cinturon_eleccion(ContextoAtaque& ctx) {
    if(ctx.slot_defensor == 0) {
        const InfoCarta& info_def = obtener_info_carta(ctx.defensor.campo[0].id_carta());
        if(info_def.es_v_o_vmax()) {
            ctx.danho += 30;
        }
    }
}

void pasiva_leccion_fervor(ContextoAtaque& ctx) {
    const InfoCarta& info_def = obtener_info_carta(ctx.defensor.campo[ctx.slot_defensor].id_carta());
    if(info_def.es_golpe_fusion()) {
        ctx.danho -= 20;
    }
}

// Tabla maestra de cartas en ROM, indexada directamente por IdCarta
constexpr InfoCarta TABLA_CARTAS[TOTAL_CARTAS] = {
    // [CARTA_NINGUNA]
    {
        CARTA_NINGUNA, " ", ESPALDA, GRATIS, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        nullptr, 0, 0, TEXTO_VACIO, 1
    },
    // [MEW_V]
    {
        MEW_V, "Mew V", V, PSIQUICO, 0, 180, false, CARTA_NINGUNA,
        ARQ_GOLPE_FUSION, SINIESTRO, LUCHA, 0, 2, false, nullptr, nullptr,
        2,
        {
            { 1, { PSIQUICO, 0, 0, 0, 0 }, 0, "Mezcla de Energia", false, false, false, nullptr, efecto_mezcla_energia },
            { 2, { PSIQUICO, NORMAL, 0, 0, 0 }, 70, "Salto Psiquico", false, false, false, nullptr, nullptr }
        },
        &bn::sprite_items::mew_v, 0, 64,
        TEXTO_MEW_V, NUM_LINEAS(TEXTO_MEW_V)
    },
    // [MEW_VMAX]
    {
        MEW_VMAX, "Mew VMAX", VMAX, PSIQUICO, 1, 310, false, MEW_V,
        ARQ_GOLPE_FUSION, SINIESTRO, LUCHA, 0, 3, false, nullptr, nullptr,
        2,
        {
            { 2, { NORMAL, NORMAL, 0, 0, 0 }, 130, "Golpe Fusion Cruzado", false, false, true, nullptr, nullptr },
            { 2, { PSIQUICO, PSIQUICO, 0, 0, 0 }, 130, "Maximilagro", true, false, false, nullptr, nullptr }
        },
        &bn::sprite_items::mew_vmax, 0, 64,
        TEXTO_MEW_VMAX, NUM_LINEAS(TEXTO_MEW_VMAX)
    },
    // [GENESECT_V]
    {
        GENESECT_V, "Genesect V", V_H, METAL, 0, 190, true, CARTA_NINGUNA,
        ARQ_GOLPE_FUSION, FUEGO, PLANTA, 2, 2, false, nullptr, nullptr,
        1,
        {
            { 3, { METAL, METAL, NORMAL, 0, 0 }, 210, "Tecno Shock", false, true, false, nullptr, nullptr },
            { 0, { 0, 0, 0, 0, 0 }, 0, "", false, false, false, nullptr, nullptr }
        },
        &bn::sprite_items::genesect_v, 0, 64,
        TEXTO_GENESECT_V, NUM_LINEAS(TEXTO_GENESECT_V)
    },
    // [MELOETTA]
    {
        MELOETTA, "Meloetta", NORMAL_C, PSIQUICO, 0, 90, false, CARTA_NINGUNA,
        ARQ_GOLPE_FUSION, SINIESTRO, LUCHA, 1, 1, false, nullptr, nullptr,
        1,
        {
            { 2, { PSIQUICO, NORMAL, 0, 0, 0 }, 70, "Eco Melodioso", false, false, false, efecto_eco_melodioso, nullptr },
            { 0, { 0, 0, 0, 0, 0 }, 0, "", false, false, false, nullptr, nullptr }
        },
        &bn::sprite_items::meloetta, -1, 50,
        TEXTO_MELOETTA, NUM_LINEAS(TEXTO_MELOETTA)
    },
    // [DEOXYS]
    {
        DEOXYS, "Deoxys", NORMAL_C, PSIQUICO, 0, 120, false, CARTA_NINGUNA,
        ARQ_GOLPE_TODOS, SINIESTRO, LUCHA, 1, 1, false, nullptr, nullptr,
        1,
        {
            { 3, { NORMAL, NORMAL, NORMAL, 0, 0 }, 80, "Impulso Fotonico", false, false, false, efecto_impulso_fotonico, nullptr },
            { 0, { 0, 0, 0, 0, 0 }, 0, "", false, false, false, nullptr, nullptr }
        },
        &bn::sprite_items::deoxys, -1, 50,
        TEXTO_DEOXYS, NUM_LINEAS(TEXTO_DEOXYS)
    },
    // [ORICORIO]
    {
        ORICORIO, "Oricorio", NORMAL_C_H, FUEGO, 0, 90, true, CARTA_NINGUNA,
        ARQ_GOLPE_FUSION, AGUA, 0, 1, 1, true, nullptr, pasiva_leccion_fervor,
        1,
        {
            { 2, { FUEGO, NORMAL, 0, 0, 0 }, 50, "Gotas Brillantes", false, false, false, nullptr, nullptr },
            { 0, { 0, 0, 0, 0, 0 }, 0, "", false, false, false, nullptr, nullptr }
        },
        &bn::sprite_items::oricorio, -1, 50,
        TEXTO_ORICORIO, NUM_LINEAS(TEXTO_ORICORIO)
    },
    // [PASE_COMBATE_VIP]
    {
        PASE_COMBATE_VIP, "Pase de Combate VIP", NO_POKEMON, OBJETO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::pase_de_combate_vip, -1, 50,
        TEXTO_PASE_VIP, NUM_LINEAS(TEXTO_PASE_VIP)
    },
    // [ORDENES_DE_JEFES]
    {
        ORDENES_DE_JEFES, "Órdenes de Jefes", NO_POKEMON, PARTIDARIO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::ordenes_de_jefes, -1, 50,
        TEXTO_ORDENES_JEFES, NUM_LINEAS(TEXTO_ORDENES_JEFES)
    },
    // [CINTURON_ELECCION]
    {
        CINTURON_ELECCION, "Cinturón Elección", NO_POKEMON, OBJETO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, pasiva_cinturon_eleccion, nullptr, 0, {},
        &bn::sprite_items::cinturon_eleccion, -1, 50,
        TEXTO_CINTURON_ELECCION, NUM_LINEAS(TEXTO_CINTURON_ELECCION)
    },
    // [CRAMOBOT]
    {
        CRAMOBOT, "Cramobot", NO_POKEMON, OBJETO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::cramobot, -1, 50,
        TEXTO_CRAMOBOT, NUM_LINEAS(TEXTO_CRAMOBOT)
    },
    // [BRILLO_DE_CAMILA]
    {
        BRILLO_DE_CAMILA, "Brillo de Camila", NO_POKEMON, PARTIDARIO, 0, 0, false, CARTA_NINGUNA,
        ARQ_GOLPE_FUSION, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::brillo_de_camila, -1, 50,
        TEXTO_BRILLO_CAMILA, NUM_LINEAS(TEXTO_BRILLO_CAMILA)
    },
    // [CUERDA_HUIDA]
    {
        CUERDA_HUIDA, "Cuerda Huida", NO_POKEMON, OBJETO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::cuerda_huida, -1, 50,
        TEXTO_CUERDA_HUIDA, NUM_LINEAS(TEXTO_CUERDA_HUIDA)
    },
    // [CRISTAL_NIEBLA]
    {
        CRISTAL_NIEBLA, "Cristal Niebla", NO_POKEMON, OBJETO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::cristal_niebla, -1, 50,
        TEXTO_CRISTAL_NIEBLA, NUM_LINEAS(TEXTO_CRISTAL_NIEBLA)
    },
    // [VIEJO_CEMENTERIO]
    {
        VIEJO_CEMENTERIO, "Viejo Cementerio", NO_POKEMON, ESTADIO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::viejo_cementerio, -1, 50,
        TEXTO_VIEJO_CEMENTERIO, NUM_LINEAS(TEXTO_VIEJO_CEMENTERIO)
    },
    // [CARAMELO_ENERGETICO]
    {
        CARAMELO_ENERGETICO, "Caramelo Energético", NO_POKEMON, OBJETO, 0, 0, false, CARTA_NINGUNA,
        ARQ_GOLPE_FUSION, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::caramelo_energetico, -1, 50,
        TEXTO_CARAMELO_ENERGETICO, NUM_LINEAS(TEXTO_CARAMELO_ENERGETICO)
    },
    // [CAMBIO]
    {
        CAMBIO, "Cambio", NO_POKEMON, OBJETO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::cambio, -1, 50,
        TEXTO_CAMBIO, NUM_LINEAS(TEXTO_CAMBIO)
    },
    // [ULTRA_BALL]
    {
        ULTRA_BALL, "Ultra Ball", NO_POKEMON, OBJETO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        &bn::sprite_items::ultra_ball, -1, 50,
        TEXTO_ULTRA_BALL, NUM_LINEAS(TEXTO_ULTRA_BALL)
    },
    // [ENERGIA_PSIQUICA]
    {
        ENERGIA_PSIQUICA, "Energía Básica Psíquica", ENERGIAS_BASICA, PSIQUICO, 0, 0, false, CARTA_NINGUNA,
        ARQ_NINGUNO, 0, 0, 0, 0, false, nullptr, nullptr, 0, {},
        nullptr, 0, 0,
        TEXTO_ENERGIA_PSIQUICA, NUM_LINEAS(TEXTO_ENERGIA_PSIQUICA)
    }
};

} // namespace

const InfoCarta& obtener_info_carta(IdCarta id) {
    if(id >= TOTAL_CARTAS) {
        return TABLA_CARTAS[CARTA_NINGUNA];
    }
    return TABLA_CARTAS[id];
}
