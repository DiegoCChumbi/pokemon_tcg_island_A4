#include "funciones_mini_energias.h"

#include "bn_sprite_palette_item.h"
#include "bn_sprite_items_mini_energia_base.h"
#include "bn_sprite_palette_items_p_mini_energia_agua.h"
#include "bn_sprite_palette_items_p_mini_energia_electrico.h"
#include "bn_sprite_palette_items_p_mini_energia_fuego.h"
#include "bn_sprite_palette_items_p_mini_energia_lucha.h"
#include "bn_sprite_palette_items_p_mini_energia_metal.h"
#include "bn_sprite_palette_items_p_mini_energia_planta.h"
#include "bn_sprite_palette_items_p_mini_energia_psiquico.h"
#include "bn_sprite_palette_items_p_mini_energia_siniestro.h"
#include "bn_sprite_palette_items_p_mini_energia_gratis.h"

namespace {

// Tabla en ROM indexada por Tipo2 (GRATIS..SINIESTRO)
constexpr const bn::sprite_palette_item* PALETAS_MINI_ENERGIA[] = {
    &bn::sprite_palette_items::p_mini_energia_gratis,    // GRATIS (0)
    nullptr,                                             // NORMAL (1) - paleta por defecto
    &bn::sprite_palette_items::p_mini_energia_agua,      // AGUA (2)
    nullptr,                                             // DRAGON (3)
    &bn::sprite_palette_items::p_mini_energia_electrico, // ELECTRICO (4)
    &bn::sprite_palette_items::p_mini_energia_fuego,     // FUEGO (5)
    &bn::sprite_palette_items::p_mini_energia_lucha,     // LUCHA (6)
    &bn::sprite_palette_items::p_mini_energia_metal,     // METAL (7)
    &bn::sprite_palette_items::p_mini_energia_planta,    // PLANTA (8)
    &bn::sprite_palette_items::p_mini_energia_psiquico,  // PSIQUICO (9)
    &bn::sprite_palette_items::p_mini_energia_siniestro  // SINIESTRO (10)
};

} // namespace

bn::sprite_ptr crear_mini_energia(uint8_t tipo, bn::fixed x, bn::fixed y) {
    bn::sprite_ptr sprite = bn::sprite_items::mini_energia_base.create_sprite(x, y);
    if(tipo <= SINIESTRO && PALETAS_MINI_ENERGIA[tipo] != nullptr) {
        sprite.set_palette(*PALETAS_MINI_ENERGIA[tipo]);
    }
    return sprite;
}

void dibuja_mini_energia(int n, int x, int y, bn::vector<bn::sprite_ptr, 10>& imagenes) {
    if(!imagenes.full()) {
        imagenes.push_back(crear_mini_energia(uint8_t(n), x, y));
    }
}

void dibuja_mini_energia(int n, bn::fixed x, bn::fixed y, bn::vector<bn::sprite_ptr, 10>& imagenes) {
    if(!imagenes.full()) {
        imagenes.push_back(crear_mini_energia(uint8_t(n), x, y));
    }
}

void dibuja_mini_energia(int n, int x, int y, bn::vector<bn::sprite_ptr, 5>& imagenes) {
    if(!imagenes.full()) {
        imagenes.push_back(crear_mini_energia(uint8_t(n), x, y));
    }
}

void dibuja_mini_energia(int n, int x, int y, bn::vector<bn::sprite_ptr, 2>& imagenes) {
    if(!imagenes.full()) {
        imagenes.push_back(crear_mini_energia(uint8_t(n), x, y));
    }
}
