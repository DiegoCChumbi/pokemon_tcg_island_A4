#include "escena_coleccion.h"
#include "base_datos_cartas.h"
#include "fuente_compacta.h"
#include "funciones_cartas_full.h"
#include "funciones_mostrar_informacion.h"

#include "bn_affine_bg_builder.h"
#include "bn_affine_bg_items_pantalla_gris.h"
#include "bn_affine_bg_ptr.h"
#include "bn_blending.h"
#include "bn_color.h"
#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_optional.h"
#include "bn_regular_bg_items_informacion_cartas.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_items_carta_back.h"
#include "bn_sprite_palette_ptr.h"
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

void aviso_modal(bn::string_view msg, int frames = 45) {
  bn::sprite_text_generator text(fuente_compacta_sprite_font);
  text.set_center_alignment();
  text.set_bg_priority(0);
  bn::vector<bn::sprite_ptr, 16> spr;
  text.generate(24, 62, msg, spr);
  for (int i = 0; i < frames; ++i) {
    bn::core::update();
  }
}

// Editor de cartas de un MazoGuardado específico
void editar_cartas_mazo(ProgresoJugador &progreso, int idx_mazo) {
  esperar_a_b_soltados();

  MazoGuardado &mazo = progreso.mazos[idx_mazo];

  // Lista de todas las cartas disponibles en el juego (1..TOTAL_CARTAS-1)
  constexpr int NUM_CARTAS = TOTAL_CARTAS - 1;
  int cursor = 0;
  int scroll = 0;
  constexpr int MAX_VISIBLES = 6;
  bool redibujar = true;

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

  bn::optional<bn::sprite_palette_ptr> pal_gris =
      bn::sprite_items::fuente_compacta.palette_item()
          .create_new_palette_optional();
  if (pal_gris.has_value()) {
    pal_gris->set_color(14, bn::color(16, 16, 16));
  }

  bn::vector<bn::sprite_ptr, 4> preview_sprites;
  bn::vector<bn::sprite_ptr, 48> list_sprites;

  while (true) {
    if (redibujar) {
      preview_sprites.clear();
      list_sprites.clear();

      if (cursor < scroll) {
        scroll = cursor;
      } else if (cursor >= scroll + MAX_VISIBLES) {
        scroll = cursor - MAX_VISIBLES + 1;
      }

      IdCarta id_actual = IdCarta(cursor + 1);
      if (progreso.inventario_cartas[id_actual] > 0 ||
          mazo.copias[id_actual] > 0) {
        preview_sprites = dibuja_carta_full(id_actual, -60, -70);
        for (bn::sprite_ptr &s : preview_sprites) {
          s.set_bg_priority(1);
        }
      }

      bn::string<32> cabecera = mazo.nombre;
      cabecera.append(" ");
      cabecera.append(bn::to_string<8>(mazo.total_cartas()));
      cabecera.append("/60");
      text_gen.generate(-6, -74, cabecera, list_sprites);

      bn::string<32> sub = "Basicos:";
      sub.append(bn::to_string<4>(mazo.contar_basicos()));
      sub.append("  Der:+ Izq:-");
      text_gen.generate(-6, -60, sub, list_sprites);

      int fin = scroll + MAX_VISIBLES;
      if (fin > NUM_CARTAS) {
        fin = NUM_CARTAS;
      }
      int y_lista = -42;
      for (int i = scroll; i < fin; ++i) {
        IdCarta id_item = IdCarta(i + 1);
        uint8_t en_mazo = mazo.copias[id_item];
        uint8_t en_inv = progreso.inventario_cartas[id_item];
        bn::string<36> linea = (i == cursor) ? "> " : "  ";
        linea.append(bn::to_string<4>(en_mazo));
        linea.append("/");
        linea.append(bn::to_string<4>(en_inv));
        linea.append(" ");
        if (en_inv > 0 || en_mazo > 0) {
          linea.append(obtener_info_carta(id_item).nombre);
        } else {
          linea.append("???");
        }
        if (list_sprites.size() < 42) {
          int ini = list_sprites.size();
          text_gen.generate(-6, y_lista, linea, list_sprites);
          if (en_inv == 0 && en_mazo == 0 && pal_gris.has_value()) {
            for (int k = ini; k < list_sprites.size(); ++k) {
              list_sprites[k].set_palette(*pal_gris);
            }
          }
        }
        y_lista += 14;
      }

      if (list_sprites.size() < 46) {
        text_gen.generate(-6, 62, "A/Der:+ Izq:- L:Info B:Fin", list_sprites);
      }
      redibujar = false;
    }

    if (bn::keypad::down_pressed()) {
      cursor = (cursor + 1) % NUM_CARTAS;
      redibujar = true;
    } else if (bn::keypad::up_pressed()) {
      cursor = (cursor - 1 + NUM_CARTAS) % NUM_CARTAS;
      redibujar = true;
    } else if (bn::keypad::right_pressed() || bn::keypad::a_pressed()) {
      IdCarta id_sel = IdCarta(cursor + 1);
      const InfoCarta &info = obtener_info_carta(id_sel);
      uint8_t max_copias = (info.tipo1 == ENERGIAS_BASICA) ? 60 : 4;
      uint8_t poseidas = progreso.inventario_cartas[id_sel];
      if (mazo.total_cartas() >= 60) {
        aviso_modal("Mazo lleno (60/60)", 30);
      } else if (mazo.copias[id_sel] >= poseidas) {
        aviso_modal("No tienes mas copias", 30);
      } else if (mazo.copias[id_sel] >= max_copias) {
        aviso_modal("Max 4 copias por carta", 30);
      } else {
        mazo.copias[id_sel]++;
        mazo.ocupado = (mazo.total_cartas() > 0);
      }
      redibujar = true;
    } else if (bn::keypad::left_pressed()) {
      IdCarta id_sel = IdCarta(cursor + 1);
      if (mazo.copias[id_sel] > 0) {
        mazo.copias[id_sel]--;
        mazo.ocupado = (mazo.total_cartas() > 0);
        redibujar = true;
      }
    } else if (bn::keypad::l_pressed()) {
      IdCarta id_sel = IdCarta(cursor + 1);
      if (progreso.inventario_cartas[id_sel] > 0 || mazo.copias[id_sel] > 0) {
        preview_sprites.clear();
        list_sprites.clear();
        bg_gris.reset();
        bg_info.reset();

        mostrar_informacion(id_sel);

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
    } else if (bn::keypad::b_pressed()) {
      esperar_a_b_soltados();
      if (idx_mazo == progreso.mazo_activo && !mazo.es_valido_para_jugar()) {
        aviso_modal("Activo requiere 60 y 1 Basico!", 50);
      } else {
        progreso.guardar_sram();
        return;
      }
      redibujar = true;
    }

    bn::core::update();
  }
}

} // namespace

void abrir_inventario_cartas(const ProgresoJugador &progreso) {
  esperar_a_b_soltados();

  constexpr int NUM_CARTAS = TOTAL_CARTAS - 1;
  int cursor = 0;
  int scroll = 0;
  constexpr int MAX_VISIBLES = 6;
  bool redibujar = true;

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

  bn::optional<bn::sprite_palette_ptr> pal_gris =
      bn::sprite_items::fuente_compacta.palette_item()
          .create_new_palette_optional();
  if (pal_gris.has_value()) {
    pal_gris->set_color(14, bn::color(16, 16, 16));
  }

  bn::vector<bn::sprite_ptr, 4> preview_sprites;
  bn::vector<bn::sprite_ptr, 48> list_sprites;

  int distintas = 0;
  int total_copias = 0;
  for (int i = 1; i < TOTAL_CARTAS; ++i) {
    if (progreso.inventario_cartas[i] > 0) {
      ++distintas;
      total_copias += progreso.inventario_cartas[i];
    }
  }

  while (true) {
    if (redibujar) {
      preview_sprites.clear();
      list_sprites.clear();

      if (cursor < scroll) {
        scroll = cursor;
      } else if (cursor >= scroll + MAX_VISIBLES) {
        scroll = cursor - MAX_VISIBLES + 1;
      }

      IdCarta id_actual = IdCarta(cursor + 1);
      if (progreso.inventario_cartas[id_actual] > 0) {
        preview_sprites = dibuja_carta_full(id_actual, -60, -70);
        for (bn::sprite_ptr &s : preview_sprites) {
          s.set_bg_priority(1);
        }
      }

      text_gen.generate(-6, -74, "Inventario de Cartas", list_sprites);

      bn::string<32> resumen = "Tipos:";
      resumen.append(bn::to_string<4>(distintas));
      resumen.append("/");
      resumen.append(bn::to_string<4>(NUM_CARTAS));
      resumen.append(" Tot:");
      resumen.append(bn::to_string<8>(total_copias));
      text_gen.generate(-6, -60, resumen, list_sprites);

      int fin = scroll + MAX_VISIBLES;
      if (fin > NUM_CARTAS) {
        fin = NUM_CARTAS;
      }
      int y_lista = -40;
      for (int i = scroll; i < fin; ++i) {
        IdCarta id_item = IdCarta(i + 1);
        uint8_t cant = progreso.inventario_cartas[id_item];
        bn::string<36> linea = (i == cursor) ? "> " : "  ";
        linea.append("x");
        linea.append(bn::to_string<4>(cant));
        linea.append(" ");
        if (cant > 0) {
          linea.append(obtener_info_carta(id_item).nombre);
        } else {
          linea.append("???");
        }
        if (list_sprites.size() < 42) {
          int ini = list_sprites.size();
          text_gen.generate(-6, y_lista, linea, list_sprites);
          if (cant == 0 && pal_gris.has_value()) {
            for (int k = ini; k < list_sprites.size(); ++k) {
              list_sprites[k].set_palette(*pal_gris);
            }
          }
        }
        y_lista += 14;
      }

      if (list_sprites.size() < 46) {
        text_gen.generate(-6, 62, "L:Info   B:Volver", list_sprites);
      }
      redibujar = false;
    }

    if (bn::keypad::down_pressed() || bn::keypad::right_pressed()) {
      cursor = (cursor + 1) % NUM_CARTAS;
      redibujar = true;
    } else if (bn::keypad::up_pressed() || bn::keypad::left_pressed()) {
      cursor = (cursor - 1 + NUM_CARTAS) % NUM_CARTAS;
      redibujar = true;
    } else if (bn::keypad::l_pressed()) {
      IdCarta id_actual = IdCarta(cursor + 1);
      if (progreso.inventario_cartas[id_actual] > 0) {
        preview_sprites.clear();
        list_sprites.clear();
        bg_gris.reset();
        bg_info.reset();

        mostrar_informacion(id_actual);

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
    } else if (bn::keypad::b_pressed()) {
      esperar_a_b_soltados();
      return;
    }

    bn::core::update();
  }
}

void abrir_gestor_mazos(ProgresoJugador &progreso) {
  esperar_a_b_soltados();

  int cursor = progreso.mazo_activo;
  int modo_submenu = -1; // -1 = lista de mazos, 0..3 = submenú del mazo
  int cursor_sub = 0;
  bool redibujar = true;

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

  bn::vector<bn::sprite_ptr, 48> sprites;

  while (true) {
    if (redibujar) {
      sprites.clear();
      text_gen.generate(-6, -74, "Inventario de Decks", sprites);

      for (int m = 0; m < MAX_MAZOS_GUARDADOS; ++m) {
        const MazoGuardado &mz = progreso.mazos[m];
        bn::string<36> linea = (m == cursor) ? "> " : "  ";
        linea.append(mz.nombre);
        linea.append(" (");
        linea.append(bn::to_string<4>(mz.total_cartas()));
        linea.append("/60)");
        if (m == progreso.mazo_activo) {
          linea.append(" [ACT]");
        }
        text_gen.generate(-6, -48 + m * 16, linea, sprites);
      }

      if (modo_submenu != -1) {
        const char *ops[4] = {"Editar Cartas", "Seleccionar Activo",
                              "Copiar del Activo", "Vaciar Mazo"};
        for (int o = 0; o < 4; ++o) {
          bn::string<32> l_op = (o == cursor_sub) ? "> " : "  ";
          l_op.append(ops[o]);
          text_gen.generate(-98, -28 + o * 14, l_op, sprites);
        }
        text_gen.generate(-6, 62, "A:Confirmar   B:Cancelar", sprites);
      } else {
        text_gen.generate(-6, 62, "A:Opciones   B:Volver", sprites);
      }
      redibujar = false;
    }

    if (modo_submenu == -1) {
      if (bn::keypad::down_pressed()) {
        cursor = (cursor + 1) % MAX_MAZOS_GUARDADOS;
        redibujar = true;
      } else if (bn::keypad::up_pressed()) {
        cursor = (cursor - 1 + MAX_MAZOS_GUARDADOS) % MAX_MAZOS_GUARDADOS;
        redibujar = true;
      } else if (bn::keypad::a_pressed()) {
        esperar_a_b_soltados();
        modo_submenu = cursor;
        cursor_sub = 0;
        redibujar = true;
      } else if (bn::keypad::b_pressed()) {
        esperar_a_b_soltados();
        progreso.guardar_sram();
        return;
      }
    } else {
      if (bn::keypad::down_pressed()) {
        cursor_sub = (cursor_sub + 1) % 4;
        redibujar = true;
      } else if (bn::keypad::up_pressed()) {
        cursor_sub = (cursor_sub + 3) % 4;
        redibujar = true;
      } else if (bn::keypad::b_pressed()) {
        esperar_a_b_soltados();
        modo_submenu = -1;
        redibujar = true;
      } else if (bn::keypad::a_pressed()) {
        esperar_a_b_soltados();
        MazoGuardado &mz = progreso.mazos[cursor];
        if (cursor_sub == 0) {
          // Editar cartas
          sprites.clear();
          bg_gris.reset();
          bg_info.reset();

          editar_cartas_mazo(progreso, cursor);

          bg_info = bn::regular_bg_items::informacion_cartas.create_bg(0, 0);
          bg_info->set_priority(1);
          bn::blending::set_transparency_alpha(0.6);
          bn::affine_bg_builder b_re(bn::affine_bg_items::pantalla_gris);
          b_re.set_position(0, 0);
          b_re.set_blending_enabled(true);
          bg_gris = b_re.build();
          bg_gris->set_priority(2);
          modo_submenu = -1;
        } else if (cursor_sub == 1) {
          // Seleccionar Activo
          if (mz.es_valido_para_jugar()) {
            progreso.mazo_activo = uint8_t(cursor);
            progreso.guardar_sram();
            aviso_modal("Mazo activo cambiado!", 35);
            modo_submenu = -1;
          } else {
            aviso_modal("Requiere 60 cartas y 1 Basico", 45);
          }
        } else if (cursor_sub == 2) {
          // Copiar del Activo
          const MazoGuardado &act = progreso.mazos[progreso.mazo_activo];
          for (int i = 0; i < TOTAL_CARTAS; ++i) {
            mz.copias[i] = act.copias[i];
          }
          mz.ocupado = true;
          progreso.guardar_sram();
          aviso_modal("Copiado del mazo activo!", 35);
          modo_submenu = -1;
        } else if (cursor_sub == 3) {
          // Vaciar Mazo
          if (cursor == progreso.mazo_activo) {
            aviso_modal("No puedes vaciar el mazo activo", 45);
          } else {
            for (int i = 0; i < TOTAL_CARTAS; ++i) {
              mz.copias[i] = 0;
            }
            mz.ocupado = false;
            progreso.guardar_sram();
            aviso_modal("Mazo vaciado", 30);
            modo_submenu = -1;
          }
        }
        redibujar = true;
      }
    }

    bn::core::update();
  }
}
