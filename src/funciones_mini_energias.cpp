#include "funciones_mini_energias.h"

#include "bn_sprite_builder.h"
#include "bn_sprite_items_mini_energia_base.h"
#include "bn_sprite_palette_item.h"
#include "bn_sprite_palette_ptr.h"
#include "bn_sprite_palette_items_p_mini_energia_agua.h"
#include "bn_sprite_palette_items_p_mini_energia_electrico.h"
#include "bn_sprite_palette_items_p_mini_energia_fuego.h"
#include "bn_sprite_palette_items_p_mini_energia_gratis.h"
#include "bn_sprite_palette_items_p_mini_energia_lucha.h"
#include "bn_sprite_palette_items_p_mini_energia_metal.h"
#include "bn_sprite_palette_items_p_mini_energia_planta.h"
#include "bn_sprite_palette_items_p_mini_energia_psiquico.h"
#include "bn_sprite_palette_items_p_mini_energia_siniestro.h"

namespace {

// Tabla en ROM indexada por Tipo2 (GRATIS..GOLPE_FUSION)
constexpr const bn::sprite_palette_item *PALETAS_MINI_ENERGIA[] = {
    &bn::sprite_palette_items::p_mini_energia_gratis, // GRATIS (0)
    nullptr, // NORMAL (1) - paleta por defecto
    &bn::sprite_palette_items::p_mini_energia_agua,      // AGUA (2)
    nullptr,                                             // DRAGON (3)
    &bn::sprite_palette_items::p_mini_energia_electrico, // ELECTRICO (4)
    &bn::sprite_palette_items::p_mini_energia_fuego,     // FUEGO (5)
    &bn::sprite_palette_items::p_mini_energia_lucha,     // LUCHA (6)
    &bn::sprite_palette_items::p_mini_energia_metal,     // METAL (7)
    &bn::sprite_palette_items::p_mini_energia_planta,    // PLANTA (8)
    &bn::sprite_palette_items::p_mini_energia_psiquico,  // PSIQUICO (9)
    &bn::sprite_palette_items::p_mini_energia_siniestro, // SINIESTRO (10)
    &bn::sprite_palette_items::p_mini_energia_gratis     // GOLPE_FUSION (11)
};

} // namespace

bn::sprite_ptr crear_mini_energia(uint8_t tipo, bn::fixed x, bn::fixed y) {
  const bn::sprite_item &base = bn::sprite_items::mini_energia_base;
  const bn::sprite_palette_item &pal =
      (tipo <= GOLPE_FUSION && PALETAS_MINI_ENERGIA[tipo] != nullptr)
          ? *PALETAS_MINI_ENERGIA[tipo]
          : base.palette_item();
  bn::optional<bn::sprite_palette_ptr> pal_opt = pal.create_palette_optional();
  if (pal_opt.has_value()) {
    return bn::sprite_item(base.shape_size(), base.tiles_item(), pal)
        .create_sprite(x, y);
  }
  return bn::sprite_item(base.shape_size(), base.tiles_item(),
                         bn::sprite_palette_items::p_mini_energia_psiquico)
      .create_sprite(x, y);
}

void dibuja_mini_energia(int n, bn::fixed x, bn::fixed y,
                         bn::ivector<bn::sprite_ptr> &imagenes) {
  if (!imagenes.full()) {
    imagenes.push_back(crear_mini_energia(uint8_t(n), x, y));
  }
}
