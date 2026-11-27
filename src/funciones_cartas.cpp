#include "funciones_cartas.h"
#include "base_datos_cartas.h"

#include "bn_sprite_palette_item.h"
#include "bn_sprite_items_carta_back.h"
#include "bn_sprite_items_base.h"
#include "bn_sprite_items_base_habilidad.h"
#include "bn_sprite_items_base_v.h"
#include "bn_sprite_items_base_v_habilidad.h"
#include "bn_sprite_items_siniestro.h"
#include "bn_sprite_items_siniestro_habilidad.h"
#include "bn_sprite_items_siniestro_v.h"
#include "bn_sprite_items_siniestro_v_habilidad.h"
#include "bn_sprite_items_vmax.h"
#include "bn_sprite_items_vmax_habilidad.h"
#include "bn_sprite_items_vstar.h"
#include "bn_sprite_items_vstar_habilidad.h"
#include "bn_sprite_items_objeto.h"
#include "bn_sprite_items_energia_agua.h"

#include "bn_sprite_palette_items_p_agua.h"
#include "bn_sprite_palette_items_p_dragon.h"
#include "bn_sprite_palette_items_p_electrico.h"
#include "bn_sprite_palette_items_p_fuego.h"
#include "bn_sprite_palette_items_p_lucha.h"
#include "bn_sprite_palette_items_p_metal.h"
#include "bn_sprite_palette_items_p_planta.h"
#include "bn_sprite_palette_items_p_psiquico.h"

#include "bn_sprite_palette_items_p_agua_habilidad.h"
#include "bn_sprite_palette_items_p_dragon_habilidad.h"
#include "bn_sprite_palette_items_p_electrico_habilidad.h"
#include "bn_sprite_palette_items_p_fuego_habilidad.h"
#include "bn_sprite_palette_items_p_lucha_habilidad.h"
#include "bn_sprite_palette_items_p_metal_habilidad.h"
#include "bn_sprite_palette_items_p_planta_habilidad.h"
#include "bn_sprite_palette_items_p_psiquico_habilidad.h"

#include "bn_sprite_palette_items_p_agua_v.h"
#include "bn_sprite_palette_items_p_dragon_v.h"
#include "bn_sprite_palette_items_p_electrico_v.h"
#include "bn_sprite_palette_items_p_fuego_v.h"
#include "bn_sprite_palette_items_p_lucha_v.h"
#include "bn_sprite_palette_items_p_metal_v.h"
#include "bn_sprite_palette_items_p_planta_v.h"
#include "bn_sprite_palette_items_p_psiquico_v.h"

#include "bn_sprite_palette_items_p_agua_v_habilidad.h"
#include "bn_sprite_palette_items_p_dragon_v_habilidad.h"
#include "bn_sprite_palette_items_p_electrico_v_habilidad.h"
#include "bn_sprite_palette_items_p_fuego_v_habilidad.h"
#include "bn_sprite_palette_items_p_lucha_v_habilidad.h"
#include "bn_sprite_palette_items_p_metal_v_habilidad.h"
#include "bn_sprite_palette_items_p_planta_v_habilidad.h"
#include "bn_sprite_palette_items_p_psiquico_v_habilidad.h"

#include "bn_sprite_palette_items_p_partidario.h"
#include "bn_sprite_palette_items_p_estadio.h"

#include "bn_sprite_palette_items_p_energia_electrica.h"
#include "bn_sprite_palette_items_p_energia_fuego.h"
#include "bn_sprite_palette_items_p_energia_lucha.h"
#include "bn_sprite_palette_items_p_energia_metal.h"
#include "bn_sprite_palette_items_p_energia_planta.h"
#include "bn_sprite_palette_items_p_energia_psiquico.h"
#include "bn_sprite_palette_items_p_energia_siniestro.h"

namespace {

// Tablas de paletas en ROM indexadas por Tipo2 (0..10)
constexpr const bn::sprite_palette_item* PALETAS_NORMAL_C[11] = {
    nullptr, nullptr,
    &bn::sprite_palette_items::p_agua,
    &bn::sprite_palette_items::p_dragon,
    &bn::sprite_palette_items::p_electrico,
    &bn::sprite_palette_items::p_fuego,
    &bn::sprite_palette_items::p_lucha,
    &bn::sprite_palette_items::p_metal,
    &bn::sprite_palette_items::p_planta,
    &bn::sprite_palette_items::p_psiquico,
    nullptr
};

constexpr const bn::sprite_palette_item* PALETAS_NORMAL_C_H[11] = {
    nullptr, nullptr,
    &bn::sprite_palette_items::p_agua_habilidad,
    &bn::sprite_palette_items::p_dragon_habilidad,
    &bn::sprite_palette_items::p_electrico_habilidad,
    &bn::sprite_palette_items::p_fuego_habilidad,
    &bn::sprite_palette_items::p_lucha_habilidad,
    &bn::sprite_palette_items::p_metal_habilidad,
    &bn::sprite_palette_items::p_planta_habilidad,
    &bn::sprite_palette_items::p_psiquico_habilidad,
    nullptr
};

constexpr const bn::sprite_palette_item* PALETAS_V[11] = {
    nullptr, nullptr,
    &bn::sprite_palette_items::p_agua_v,
    &bn::sprite_palette_items::p_dragon_v,
    &bn::sprite_palette_items::p_electrico_v,
    &bn::sprite_palette_items::p_fuego_v,
    &bn::sprite_palette_items::p_lucha_v,
    &bn::sprite_palette_items::p_metal_v,
    &bn::sprite_palette_items::p_planta_v,
    &bn::sprite_palette_items::p_psiquico_v,
    nullptr
};

constexpr const bn::sprite_palette_item* PALETAS_V_H[11] = {
    nullptr, nullptr,
    &bn::sprite_palette_items::p_agua_v_habilidad,
    &bn::sprite_palette_items::p_dragon_v_habilidad,
    &bn::sprite_palette_items::p_electrico_v_habilidad,
    &bn::sprite_palette_items::p_fuego_v_habilidad,
    &bn::sprite_palette_items::p_lucha_v_habilidad,
    &bn::sprite_palette_items::p_metal_v_habilidad,
    &bn::sprite_palette_items::p_planta_v_habilidad,
    &bn::sprite_palette_items::p_psiquico_v_habilidad,
    nullptr
};

constexpr const bn::sprite_palette_item* PALETAS_ENERGIA[11] = {
    nullptr, nullptr,
    nullptr, // AGUA es la base
    nullptr,
    &bn::sprite_palette_items::p_energia_electrica,
    &bn::sprite_palette_items::p_energia_fuego,
    &bn::sprite_palette_items::p_energia_lucha,
    &bn::sprite_palette_items::p_energia_metal,
    &bn::sprite_palette_items::p_energia_planta,
    &bn::sprite_palette_items::p_energia_psiquico,
    &bn::sprite_palette_items::p_energia_siniestro
};

} // namespace

bn::sprite_ptr crear_sprite_carta_tipos(uint8_t tipo1, uint8_t tipo2, bn::fixed x, bn::fixed y) {
    if(tipo2 > SINIESTRO) {
        tipo2 = NORMAL;
    }

    switch(tipo1) {
    case ESPALDA:
        return bn::sprite_items::carta_back.create_sprite(x, y);

    case NORMAL_C: {
        if(tipo2 == SINIESTRO) {
            return bn::sprite_items::siniestro.create_sprite(x, y);
        }
        bn::sprite_ptr s = bn::sprite_items::base.create_sprite(x, y);
        if(PALETAS_NORMAL_C[tipo2] != nullptr) {
            s.set_palette(*PALETAS_NORMAL_C[tipo2]);
        }
        return s;
    }
    case NORMAL_C_H: {
        if(tipo2 == SINIESTRO) {
            return bn::sprite_items::siniestro_habilidad.create_sprite(x, y);
        }
        bn::sprite_ptr s = bn::sprite_items::base_habilidad.create_sprite(x, y);
        if(PALETAS_NORMAL_C_H[tipo2] != nullptr) {
            s.set_palette(*PALETAS_NORMAL_C_H[tipo2]);
        }
        return s;
    }
    case V: {
        if(tipo2 == SINIESTRO) {
            return bn::sprite_items::siniestro_v.create_sprite(x, y);
        }
        bn::sprite_ptr s = bn::sprite_items::base_v.create_sprite(x, y);
        if(PALETAS_V[tipo2] != nullptr) {
            s.set_palette(*PALETAS_V[tipo2]);
        }
        return s;
    }
    case V_H: {
        if(tipo2 == SINIESTRO) {
            return bn::sprite_items::siniestro_v_habilidad.create_sprite(x, y);
        }
        bn::sprite_ptr s = bn::sprite_items::base_v_habilidad.create_sprite(x, y);
        if(PALETAS_V_H[tipo2] != nullptr) {
            s.set_palette(*PALETAS_V_H[tipo2]);
        }
        return s;
    }
    case VSTAR:
        return bn::sprite_items::vstar.create_sprite(x, y);
    case VSTAR_H:
        return bn::sprite_items::vstar_habilidad.create_sprite(x, y);
    case VMAX:
        return bn::sprite_items::vmax.create_sprite(x, y);
    case VMAX_H:
        return bn::sprite_items::vmax_habilidad.create_sprite(x, y);

    case NO_POKEMON: {
        bn::sprite_ptr s = bn::sprite_items::objeto.create_sprite(x, y);
        if(tipo2 == PARTIDARIO) {
            s.set_palette(bn::sprite_palette_items::p_partidario);
        } else if(tipo2 == ESTADIO) {
            s.set_palette(bn::sprite_palette_items::p_estadio);
        }
        return s;
    }
    case ENERGIAS_BASICA: {
        bn::sprite_ptr s = bn::sprite_items::energia_agua.create_sprite(x, y);
        if(PALETAS_ENERGIA[tipo2] != nullptr) {
            s.set_palette(*PALETAS_ENERGIA[tipo2]);
        }
        return s;
    }
    default:
        return bn::sprite_items::carta_back.create_sprite(x, y);
    }
}

bn::sprite_ptr crear_sprite_carta(IdCarta id, bn::fixed x, bn::fixed y, bool boca_abajo) {
    if(boca_abajo || id == CARTA_NINGUNA) {
        return bn::sprite_items::carta_back.create_sprite(x, y);
    }
    const InfoCarta& info = obtener_info_carta(id);
    return crear_sprite_carta_tipos(info.tipo1, info.tipo2, x, y);
}
