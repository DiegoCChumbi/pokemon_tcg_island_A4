#include "funciones_cartas_full.h"
#include "base_datos_cartas.h"

#include "bn_sprite_builder.h"
#include "bn_sprite_palette_item.h"
#include "bn_sprite_palette_ptr.h"

// Bases
#include "bn_sprite_items_full_no_pokemon_base.h"
#include "bn_sprite_items_energia_full_golpe_fusion.h"
#include "bn_sprite_items_full_normal_base.h"
#include "bn_sprite_items_full_v_base.h"
#include "bn_sprite_items_full_vmax_base.h"

// Paletas normal
#include "bn_sprite_palette_items_p_full_normal_agua.h"
#include "bn_sprite_palette_items_p_full_normal_dragon.h"
#include "bn_sprite_palette_items_p_full_normal_electrico.h"
#include "bn_sprite_palette_items_p_full_normal_fuego.h"
#include "bn_sprite_palette_items_p_full_normal_lucha.h"
#include "bn_sprite_palette_items_p_full_normal_metal.h"
#include "bn_sprite_palette_items_p_full_normal_planta.h"
#include "bn_sprite_palette_items_p_full_normal_psiquico.h"
#include "bn_sprite_palette_items_p_full_normal_siniestro.h"

// Paletas V
#include "bn_sprite_palette_items_p_full_v_agua.h"
#include "bn_sprite_palette_items_p_full_v_dragon.h"
#include "bn_sprite_palette_items_p_full_v_electrico.h"
#include "bn_sprite_palette_items_p_full_v_fuego.h"
#include "bn_sprite_palette_items_p_full_v_lucha.h"
#include "bn_sprite_palette_items_p_full_v_metal.h"
#include "bn_sprite_palette_items_p_full_v_planta.h"
#include "bn_sprite_palette_items_p_full_v_psiquico.h"
#include "bn_sprite_palette_items_p_full_v_siniestro.h"

// Paletas VMAX
#include "bn_sprite_palette_items_p_full_vmax_agua.h"
#include "bn_sprite_palette_items_p_full_vmax_dragon.h"
#include "bn_sprite_palette_items_p_full_vmax_electrico.h"
#include "bn_sprite_palette_items_p_full_vmax_fuego.h"
#include "bn_sprite_palette_items_p_full_vmax_lucha.h"
#include "bn_sprite_palette_items_p_full_vmax_metal.h"
#include "bn_sprite_palette_items_p_full_vmax_planta.h"
#include "bn_sprite_palette_items_p_full_vmax_psiquico.h"
#include "bn_sprite_palette_items_p_full_vmax_siniestro.h"

// Paletas no pokemon
#include "bn_sprite_palette_items_p_full_no_pokemon_estadio.h"
#include "bn_sprite_palette_items_p_full_no_pokemon_partidario.h"

// Energias basicas full
#include "bn_sprite_items_energia_full_agua.h"
#include "bn_sprite_items_energia_full_electrico.h"
#include "bn_sprite_items_energia_full_fuego.h"
#include "bn_sprite_items_energia_full_lucha.h"
#include "bn_sprite_items_energia_full_metal.h"
#include "bn_sprite_items_energia_full_planta.h"
#include "bn_sprite_items_energia_full_psiquico.h"
#include "bn_sprite_items_energia_full_siniestro.h"

namespace {

constexpr const bn::sprite_palette_item *PALETAS_FULL_NORMAL[11] = {
    nullptr,
    nullptr,
    &bn::sprite_palette_items::p_full_normal_agua,
    &bn::sprite_palette_items::p_full_normal_dragon,
    &bn::sprite_palette_items::p_full_normal_electrico,
    &bn::sprite_palette_items::p_full_normal_fuego,
    &bn::sprite_palette_items::p_full_normal_lucha,
    &bn::sprite_palette_items::p_full_normal_metal,
    &bn::sprite_palette_items::p_full_normal_planta,
    &bn::sprite_palette_items::p_full_normal_psiquico,
    &bn::sprite_palette_items::p_full_normal_siniestro};

constexpr const bn::sprite_palette_item *PALETAS_FULL_V[11] = {
    nullptr,
    nullptr,
    &bn::sprite_palette_items::p_full_v_agua,
    &bn::sprite_palette_items::p_full_v_dragon,
    &bn::sprite_palette_items::p_full_v_electrico,
    &bn::sprite_palette_items::p_full_v_fuego,
    &bn::sprite_palette_items::p_full_v_lucha,
    &bn::sprite_palette_items::p_full_v_metal,
    &bn::sprite_palette_items::p_full_v_planta,
    &bn::sprite_palette_items::p_full_v_psiquico,
    &bn::sprite_palette_items::p_full_v_siniestro};

constexpr const bn::sprite_palette_item *PALETAS_FULL_VMAX[11] = {
    nullptr,
    nullptr,
    &bn::sprite_palette_items::p_full_vmax_agua,
    &bn::sprite_palette_items::p_full_vmax_dragon,
    &bn::sprite_palette_items::p_full_vmax_electrico,
    &bn::sprite_palette_items::p_full_vmax_fuego,
    &bn::sprite_palette_items::p_full_vmax_lucha,
    &bn::sprite_palette_items::p_full_vmax_metal,
    &bn::sprite_palette_items::p_full_vmax_planta,
    &bn::sprite_palette_items::p_full_vmax_psiquico,
    &bn::sprite_palette_items::p_full_vmax_siniestro};

constexpr const bn::sprite_item *SPRITES_FULL_ENERGIA[11] = {
    nullptr,
    nullptr,
    &bn::sprite_items::energia_full_agua,
    nullptr,
    &bn::sprite_items::energia_full_electrico,
    &bn::sprite_items::energia_full_fuego,
    &bn::sprite_items::energia_full_lucha,
    &bn::sprite_items::energia_full_metal,
    &bn::sprite_items::energia_full_planta,
    &bn::sprite_items::energia_full_psiquico,
    &bn::sprite_items::energia_full_siniestro};

void agregar_marco_triple(const bn::sprite_item &base_item,
                          const bn::sprite_palette_item *paleta, int x, int y,
                          bn::vector<bn::sprite_ptr, 4> &imagen) {
  const bn::sprite_palette_item &pal_ref =
      paleta != nullptr ? *paleta : base_item.palette_item();
  bn::optional<bn::sprite_palette_ptr> pal_opt =
      pal_ref.create_palette_optional();
  if (!pal_opt.has_value()) {
    return;
  }
  const bn::sprite_item item(base_item.shape_size(), base_item.tiles_item(),
                             pal_ref);
  for (int n = 0; n < 3; ++n) {
    bn::optional<bn::sprite_ptr> s =
        item.create_sprite_optional(x, y + 64 * n, n);
    if (s.has_value()) {
      imagen.push_back(bn::move(*s));
    }
  }
}

} // namespace

bn::vector<bn::sprite_ptr, 4> dibuja_carta_full(IdCarta id, int x, int y) {
  bn::vector<bn::sprite_ptr, 4> imagen;
  if (id == CARTA_NINGUNA) {
    return imagen;
  }

  const InfoCarta &info = obtener_info_carta(id);
  uint8_t t1 = info.tipo1;
  uint8_t t2 = info.tipo2 <= uint8_t(SINIESTRO) ? info.tipo2 : uint8_t(NORMAL);

  switch (t1) {
  case NORMAL_C:
  case NORMAL_C_H:
    agregar_marco_triple(bn::sprite_items::full_normal_base,
                         PALETAS_FULL_NORMAL[t2], x, y, imagen);
    break;

  case V:
  case V_H:
    agregar_marco_triple(bn::sprite_items::full_v_base, PALETAS_FULL_V[t2], x,
                         y, imagen);
    break;

  case VMAX:
  case VMAX_H:
    agregar_marco_triple(bn::sprite_items::full_vmax_base,
                         PALETAS_FULL_VMAX[t2], x, y, imagen);
    break;

  case NO_POKEMON: {
    const bn::sprite_palette_item *pal = nullptr;
    if (t2 == PARTIDARIO) {
      pal = &bn::sprite_palette_items::p_full_no_pokemon_partidario;
    } else if (t2 == ESTADIO) {
      pal = &bn::sprite_palette_items::p_full_no_pokemon_estadio;
    }
    agregar_marco_triple(bn::sprite_items::full_no_pokemon_base, pal, x, y,
                         imagen);
    break;
  }
  case ENERGIAS_BASICA: {
    const bn::sprite_item *item_energia = SPRITES_FULL_ENERGIA[t2];
    if (item_energia == nullptr) {
      item_energia = &bn::sprite_items::energia_full_psiquico;
    }
    agregar_marco_triple(*item_energia, nullptr, x, y, imagen);
    return imagen;
  }
  case ENERGIAS_ESPECIAL: {
    agregar_marco_triple(bn::sprite_items::energia_full_golpe_fusion, nullptr,
                         x, y, imagen);
    return imagen;
  }
  default:
    return imagen;
  }

  // Agrega el arte central si existe en la tabla
  if (info.arte_full != nullptr) {
    bn::optional<bn::sprite_palette_ptr> pal_arte =
        info.arte_full->palette_item().create_palette_optional();
    if (pal_arte.has_value()) {
      bn::optional<bn::sprite_ptr> arte = info.arte_full->create_sprite_optional(
          x + info.offset_x_arte, y + info.offset_y_arte);
      if (arte.has_value()) {
        imagen.push_back(bn::move(*arte));
      }
    }
  }

  return imagen;
}
