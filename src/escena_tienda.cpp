#include "escena_tienda.h"
#include "base_datos_cartas.h"
#include "fuente_compacta.h"
#include "funciones_cartas_full.h"
#include "funciones_mostrar_informacion.h"

#include "bn_affine_bg_builder.h"
#include "bn_affine_bg_items_pantalla_gris.h"
#include "bn_affine_bg_ptr.h"
#include "bn_blending.h"
#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_optional.h"
#include "bn_regular_bg_items_informacion_cartas.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_items_spr_sobre.h"
#include "bn_sprite_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_string.h"
#include "bn_vector.h"

namespace {

void esperar_a_b_soltados() {
  while (bn::keypad::a_held() || bn::keypad::b_held()) {
    bn::core::update();
  }
}

// Cartas clave para completar el mazo competitivo Golpe Fusión
constexpr IdCarta POOL_CLAVE[] = {
    MEW_V,           MEW_VMAX,         GENESECT_V,        ENERGIA_GOLPE_FUSION,
    PASE_COMBATE_VIP, BRILLO_DE_CAMILA, ORDENES_DE_JEFES, CINTURON_ELECCION,
    CRAMOBOT};
constexpr int NUM_POOL_CLAVE = sizeof(POOL_CLAVE) / sizeof(POOL_CLAVE[0]);

IdCarta sortear_carta_sobre(const ProgresoJugador &progreso, int indice_en_sobre,
                            int total_sobre, bn::random &random) {
  // La última carta del sobre garantiza una carta clave (priorizando las que
  // aún no tengas a 4 copias)
  if (indice_en_sobre == total_sobre - 1) {
    bn::vector<IdCarta, 16> faltantes;
    for (int i = 0; i < NUM_POOL_CLAVE; ++i) {
      IdCarta id = POOL_CLAVE[i];
      if (progreso.inventario_cartas[id] < 4) {
        faltantes.push_back(id);
      }
    }
    if (!faltantes.empty()) {
      return faltantes[random.get_int(0, faltantes.size())];
    }
    return POOL_CLAVE[random.get_int(0, NUM_POOL_CLAVE)];
  }

  // Para el resto de cartas del sobre, priorizar cartas con < 4 copias (75%)
  if (random.get_int(0, 4) != 0) {
    bn::vector<IdCarta, 24> candidatos;
    for (int i = 1; i < TOTAL_CARTAS; ++i) {
      IdCarta id = IdCarta(i);
      uint8_t tope =
          (obtener_info_carta(id).tipo1 == ENERGIAS_BASICA) ? 16 : 4;
      if (progreso.inventario_cartas[id] < tope) {
        candidatos.push_back(id);
      }
    }
    if (!candidatos.empty()) {
      return candidatos[random.get_int(0, candidatos.size())];
    }
  }

  return IdCarta(random.get_int(1, TOTAL_CARTAS));
}

void abrir_sobre_animado(ProgresoJugador &progreso, bn::random &random) {
  esperar_a_b_soltados();

  int cantidad = progreso.cartas_por_sobre;
  if (cantidad <= 0 || cantidad > 10) {
    cantidad = CARTAS_POR_SOBRE_DEFAULT;
  }

  bn::vector<IdCarta, 10> obtenidas;
  bn::vector<bool, 10> es_nueva;
  for (int i = 0; i < cantidad; ++i) {
    IdCarta c = sortear_carta_sobre(progreso, i, cantidad, random);
    obtenidas.push_back(c);
    es_nueva.push_back(progreso.inventario_cartas[c] == 0);
    if (progreso.inventario_cartas[c] < 99) {
      progreso.inventario_cartas[c]++;
    }
  }
  progreso.guardar_sram();

  bn::blending::set_transparency_alpha(0.6);
  bn::optional<bn::regular_bg_ptr> bg_info =
      bn::regular_bg_items::informacion_cartas.create_bg(0, 0);
  bg_info->set_priority(1);

  bn::affine_bg_builder builder(bn::affine_bg_items::pantalla_gris);
  builder.set_position(0, 0);
  builder.set_blending_enabled(true);
  bn::optional<bn::affine_bg_ptr> bg_gris = builder.build();
  bg_gris->set_priority(2);

  bn::sprite_text_generator text_gen(fuente_compacta_sprite_font);
  text_gen.set_left_alignment();
  text_gen.set_bg_priority(1);

  bn::vector<bn::sprite_ptr, 4> preview_sprites;
  bn::vector<bn::sprite_ptr, 32> text_sprites;

  int idx = 0;
  bool redibujar = true;
  while (idx < cantidad) {
    if (redibujar) {
      preview_sprites.clear();
      text_sprites.clear();

      IdCarta id = obtenidas[idx];
      const InfoCarta &info = obtener_info_carta(id);

      preview_sprites = dibuja_carta_full(id, -60, -70);
      for (bn::sprite_ptr &s : preview_sprites) {
        s.set_bg_priority(1);
      }

      bn::string<32> titulo = "Sobre Golpe Fusion (";
      titulo.append(bn::to_string<4>(idx + 1));
      titulo.append("/");
      titulo.append(bn::to_string<4>(cantidad));
      titulo.append(")");
      text_gen.generate(-6, -72, titulo, text_sprites);

      text_gen.generate(-6, -42, info.nombre, text_sprites);

      if (es_nueva[idx]) {
        text_gen.generate(-6, -24, "NUEVA CARTA!", text_sprites);
      }

      bn::string<32> copias_txt = "En inventario: x";
      copias_txt.append(bn::to_string<4>(progreso.inventario_cartas[id]));
      text_gen.generate(-6, -8, copias_txt, text_sprites);

      text_gen.generate(-6, 62,
                        (idx + 1 < cantidad) ? "A:Siguiente   L:Info"
                                             : "A:Terminar    L:Info",
                        text_sprites);
      redibujar = false;
    }

    if (bn::keypad::a_pressed()) {
      esperar_a_b_soltados();
      ++idx;
      redibujar = true;
    } else if (bn::keypad::l_pressed()) {
      IdCarta id = obtenidas[idx];
      preview_sprites.clear();
      text_sprites.clear();
      bg_gris.reset();
      bg_info.reset();

      mostrar_informacion(id);

      bg_info = bn::regular_bg_items::informacion_cartas.create_bg(0, 0);
      bg_info->set_priority(1);
      bn::blending::set_transparency_alpha(0.6);
      bn::affine_bg_builder b_re(bn::affine_bg_items::pantalla_gris);
      b_re.set_position(0, 0);
      b_re.set_blending_enabled(true);
      bg_gris = b_re.build();
      bg_gris->set_priority(2);
      redibujar = true;
    }

    random.update();
    bn::core::update();
  }
}

} // namespace

void abrir_tienda_sobres(ProgresoJugador &progreso, bn::random &random) {
  esperar_a_b_soltados();

  bn::blending::set_transparency_alpha(0.6);
  bn::optional<bn::regular_bg_ptr> bg_info =
      bn::regular_bg_items::informacion_cartas.create_bg(0, 0);
  bg_info->set_priority(1);

  bn::affine_bg_builder builder(bn::affine_bg_items::pantalla_gris);
  builder.set_position(0, 0);
  builder.set_blending_enabled(true);
  bn::optional<bn::affine_bg_ptr> bg_gris = builder.build();
  bg_gris->set_priority(2);

  bn::optional<bn::sprite_ptr> icono_sobre =
      bn::sprite_items::spr_sobre.create_sprite_optional(-60, -10);
  if (icono_sobre.has_value()) {
    icono_sobre->set_bg_priority(1);
  }

  bn::sprite_text_generator text_gen(fuente_compacta_sprite_font);
  text_gen.set_left_alignment();
  text_gen.set_bg_priority(1);

  bn::vector<bn::sprite_ptr, 40> text_sprites;
  bn::string<32> mensaje_estado = "";
  bool redibujar = true;

  while (true) {
    if (redibujar) {
      text_sprites.clear();
      text_gen.generate(-6, -74, "Tienda de Sobres", text_sprites);

      bn::string<32> dinero = "Pokedolares: $";
      dinero.append(bn::to_string<12>(progreso.pokedolares));
      text_gen.generate(-6, -54, dinero, text_sprites);

      text_gen.generate(-6, -28, "> Sobre Golpe Fusion", text_sprites);

      bn::string<32> detalle = "  Precio: $";
      detalle.append(bn::to_string<8>(PRECIO_SOBRE_GOLPE_FUSION));
      detalle.append(" (");
      detalle.append(bn::to_string<4>(progreso.cartas_por_sobre));
      detalle.append(" cartas)");
      text_gen.generate(-6, -14, detalle, text_sprites);

      if (!mensaje_estado.empty()) {
        text_gen.generate(-6, 18, mensaje_estado, text_sprites);
      }

      text_gen.generate(-6, 62, "A:Comprar sobre   B:Salir", text_sprites);
      redibujar = false;
    }

    if (bn::keypad::a_pressed()) {
      esperar_a_b_soltados();
      if (progreso.pokedolares < PRECIO_SOBRE_GOLPE_FUSION) {
        mensaje_estado = "No tienes suficientes $!";
        redibujar = true;
      } else {
        progreso.pokedolares -= PRECIO_SOBRE_GOLPE_FUSION;
        mensaje_estado = "";
        text_sprites.clear();
        icono_sobre.reset();
        bg_gris.reset();
        bg_info.reset();

        abrir_sobre_animado(progreso, random);

        bg_info = bn::regular_bg_items::informacion_cartas.create_bg(0, 0);
        bg_info->set_priority(1);
        bn::blending::set_transparency_alpha(0.6);
        bn::affine_bg_builder b_re(bn::affine_bg_items::pantalla_gris);
        b_re.set_position(0, 0);
        b_re.set_blending_enabled(true);
        bg_gris = b_re.build();
        bg_gris->set_priority(2);
        icono_sobre =
            bn::sprite_items::spr_sobre.create_sprite_optional(-60, -10);
        if (icono_sobre.has_value()) {
          icono_sobre->set_bg_priority(1);
        }
        redibujar = true;
      }
    } else if (bn::keypad::b_pressed()) {
      esperar_a_b_soltados();
      return;
    }

    random.update();
    bn::core::update();
  }
}
