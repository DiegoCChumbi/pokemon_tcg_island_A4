#include "escena_mapa.h"
#include "escena_coleccion.h"
#include "escena_tienda.h"
#include "fuente_compacta.h"
#include "funciones_combate.h"

#include "bn_affine_bg_builder.h"
#include "bn_affine_bg_items_pantalla_gris.h"
#include "bn_affine_bg_ptr.h"
#include "bn_blending.h"
#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_optional.h"
#include "bn_rect_window.h"
#include "bn_regular_bg_items_sala_mapa.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_items_player.h"
#include "bn_sprite_items_spr_npc_1.h"
#include "bn_sprite_items_spr_npc_2.h"
#include "bn_sprite_items_spr_vendedor.h"
#include "bn_sprite_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_string.h"
#include "bn_vector.h"
#include "bn_window.h"

namespace {

enum DirMapa : uint8_t {
  MAPA_ABAJO = 0,
  MAPA_ARRIBA = 1,
  MAPA_IZQUIERDA = 2,
  MAPA_DERECHA = 3
};

constexpr int ANCHO_TILES = 15;
constexpr int ALTO_TILES = 10;

// Posiciones fijas en cuadrícula (15x10 tiles de 16x16)
constexpr int VENDEDOR_TX = 3;
constexpr int VENDEDOR_TY = 1;

constexpr int NPC1_TX = 11;
constexpr int NPC1_TY = 3;

constexpr int NPC2_TX = 11;
constexpr int NPC2_TY = 6;

constexpr int tile_a_px_x(int tx) { return -112 + tx * 16; }
constexpr int tile_a_px_y(int ty) { return -72 + ty * 16; }

void esperar_a_b_start_soltados() {
  while (bn::keypad::a_held() || bn::keypad::b_held() ||
         bn::keypad::start_held()) {
    bn::core::update();
  }
}

DirMapa direccion_opuesta(DirMapa d) {
  switch (d) {
  case MAPA_ABAJO:
    return MAPA_ARRIBA;
  case MAPA_ARRIBA:
    return MAPA_ABAJO;
  case MAPA_IZQUIERDA:
    return MAPA_DERECHA;
  default:
    return MAPA_IZQUIERDA;
  }
}

bool casilla_bloqueada(int tx, int ty) {
  // Paredes exteriores
  if (tx <= 0 || tx >= ANCHO_TILES - 1 || ty <= 0 || ty >= ALTO_TILES - 1) {
    return true;
  }
  // Mostrador de tienda (tx=2..4, ty=2) y posición del vendedor
  if (ty == 2 && tx >= 2 && tx <= 4) {
    return true;
  }
  if (tx == VENDEDOR_TX && ty == VENDEDOR_TY) {
    return true;
  }
  // NPCs oponentes
  if ((tx == NPC1_TX && ty == NPC1_TY) || (tx == NPC2_TX && ty == NPC2_TY)) {
    return true;
  }
  return false;
}

struct CajaDialogoMapa {
  bn::affine_bg_ptr gris;

  CajaDialogoMapa(bn::fixed top, bn::fixed left, bn::fixed bottom,
                  bn::fixed right)
      : gris(crear_bg()) {
    bn::blending::set_transparency_alpha(0.82);
    bn::window::outside().set_show_bg(gris, false);
    bn::rect_window win = bn::rect_window::internal();
    win.set_boundaries(top, left, bottom, right);
    win.set_show_bg(gris, true);
    win.set_show_sprites(true);
    win.set_show_blending(true);
  }

  ~CajaDialogoMapa() {
    bn::rect_window::internal().restore_boundaries();
    bn::window::outside().set_show_bg(gris, true);
    bn::blending::set_transparency_alpha(1.0);
  }

  static bn::affine_bg_ptr crear_bg() {
    bn::affine_bg_builder builder(bn::affine_bg_items::pantalla_gris);
    builder.set_position(0, 0);
    builder.set_blending_enabled(true);
    bn::affine_bg_ptr bg = builder.build();
    bg.set_priority(1);
    return bg;
  }
};

void mostrar_dialogo_mapa(bn::string_view linea1, bn::string_view linea2 = "") {
  esperar_a_b_start_soltados();
  CajaDialogoMapa caja(34, -116, 76, 116);
  bn::sprite_text_generator text(fuente_compacta_sprite_font);
  text.set_left_alignment();
  text.set_bg_priority(0);
  bn::vector<bn::sprite_ptr, 32> sprites;
  text.generate(-108, 46, linea1, sprites);
  if (!linea2.empty()) {
    text.generate(-108, 60, linea2, sprites);
  }
  while (!bn::keypad::a_pressed() && !bn::keypad::b_pressed()) {
    bn::core::update();
  }
  esperar_a_b_start_soltados();
}

bool preguntar_si_no_mapa(bn::string_view pregunta) {
  esperar_a_b_start_soltados();
  CajaDialogoMapa caja(34, -116, 76, 116);
  bn::sprite_text_generator text(fuente_compacta_sprite_font);
  text.set_left_alignment();
  text.set_bg_priority(0);
  bn::vector<bn::sprite_ptr, 32> sprites;
  text.generate(-108, 46, pregunta, sprites);
  text.generate(-108, 60, "A: Si (Duelo)    B: No", sprites);

  while (true) {
    if (bn::keypad::a_pressed()) {
      esperar_a_b_start_soltados();
      return true;
    }
    if (bn::keypad::b_pressed()) {
      esperar_a_b_start_soltados();
      return false;
    }
    bn::core::update();
  }
}

// Menú START: devuelve 0=Cerrar, 1=Mazos, 2=Cartas, 3=Tienda, 4=Guardar
int abrir_menu_pausa_mapa(const ProgresoJugador &progreso) {
  esperar_a_b_start_soltados();

  CajaDialogoMapa caja(-74, 16, 56, 116);
  bn::sprite_text_generator text(fuente_compacta_sprite_font);
  text.set_left_alignment();
  text.set_bg_priority(0);

  const char *opciones[5] = {"Mazos", "Cartas", "Tienda", "Guardar", "Cerrar"};
  int cursor = 0;
  bool redibujar = true;
  bn::vector<bn::sprite_ptr, 40> sprites;

  while (true) {
    if (redibujar) {
      sprites.clear();
      bn::string<24> din = "$ ";
      din.append(bn::to_string<12>(progreso.pokedolares));
      text.generate(24, -64, din, sprites);

      bn::string<24> vic = "Vict: ";
      vic.append(bn::to_string<8>(progreso.victorias));
      text.generate(24, -52, vic, sprites);

      for (int i = 0; i < 5; ++i) {
        bn::string<24> l = (i == cursor) ? "> " : "  ";
        l.append(opciones[i]);
        text.generate(24, -30 + i * 14, l, sprites);
      }
      redibujar = false;
    }

    if (bn::keypad::down_pressed()) {
      cursor = (cursor + 1) % 5;
      redibujar = true;
    } else if (bn::keypad::up_pressed()) {
      cursor = (cursor + 4) % 5;
      redibujar = true;
    } else if (bn::keypad::b_pressed() || bn::keypad::start_pressed()) {
      esperar_a_b_start_soltados();
      return 0;
    } else if (bn::keypad::a_pressed()) {
      esperar_a_b_start_soltados();
      if (cursor == 4) {
        return 0;
      }
      return cursor + 1;
    }

    bn::core::update();
  }
}

struct RecursosVisualesSala {
  bn::optional<bn::regular_bg_ptr> bg;
  bn::optional<bn::sprite_ptr> jugador;
  bn::optional<bn::sprite_ptr> vendedor;
  bn::optional<bn::sprite_ptr> npc1;
  bn::optional<bn::sprite_ptr> npc2;
  bn::vector<bn::sprite_ptr, 16> hud;

  void liberar() {
    hud.clear();
    jugador.reset();
    vendedor.reset();
    npc1.reset();
    npc2.reset();
    bg.reset();
  }

  void construir(int j_tx, int j_ty, DirMapa j_dir, DirMapa dir_npc1,
                 DirMapa dir_npc2, const ProgresoJugador &progreso) {
    liberar();
    bg = bn::regular_bg_items::sala_mapa.create_bg(0, 0);
    bg->set_priority(3);

    vendedor = bn::sprite_items::spr_vendedor.create_sprite(
        tile_a_px_x(VENDEDOR_TX), tile_a_px_y(VENDEDOR_TY), MAPA_ABAJO * 3);
    vendedor->set_z_order(-VENDEDOR_TY);
    npc1 = bn::sprite_items::spr_npc_1.create_sprite(
        tile_a_px_x(NPC1_TX), tile_a_px_y(NPC1_TY), dir_npc1 * 3);
    npc1->set_z_order(-NPC1_TY);
    npc2 = bn::sprite_items::spr_npc_2.create_sprite(
        tile_a_px_x(NPC2_TX), tile_a_px_y(NPC2_TY), dir_npc2 * 3);
    npc2->set_z_order(-NPC2_TY);
    jugador = bn::sprite_items::player.create_sprite(
        tile_a_px_x(j_tx), tile_a_px_y(j_ty) - 8, j_dir * 3);
    jugador->set_z_order(-j_ty);

    refrescar_hud(progreso);
  }

  void refrescar_hud(const ProgresoJugador &progreso) {
    hud.clear();
    bn::sprite_text_generator text(fuente_compacta_sprite_font);
    text.set_left_alignment();
    text.set_bg_priority(0);
    bn::string<32> info = "$";
    info.append(bn::to_string<12>(progreso.pokedolares));
    info.append("  Mazo:");
    info.append(progreso.mazos[progreso.mazo_activo].nombre);
    text.generate(-114, -74, info, hud);
  }
};

} // namespace

void ejecutar_escena_mapa(ProgresoJugador &progreso, bn::random &random) {
  int j_tx = 7;
  int j_ty = 7;
  DirMapa j_dir = MAPA_ARRIBA;
  DirMapa dir_npc1 = MAPA_IZQUIERDA;
  DirMapa dir_npc2 = MAPA_IZQUIERDA;
  bool pie_alterno = false;

  RecursosVisualesSala sala;
  sala.construir(j_tx, j_ty, j_dir, dir_npc1, dir_npc2, progreso);

  while (true) {
    random.update();

    // 1. Movimiento por cuadrícula estilo Pokémon GBA (al mantener la cruceta)
    int dx = 0;
    int dy = 0;
    DirMapa nueva_dir = j_dir;
    bool intento_mover = false;

    if (bn::keypad::down_held()) {
      dy = 1;
      nueva_dir = MAPA_ABAJO;
      intento_mover = true;
    } else if (bn::keypad::up_held()) {
      dy = -1;
      nueva_dir = MAPA_ARRIBA;
      intento_mover = true;
    } else if (bn::keypad::left_held()) {
      dx = -1;
      nueva_dir = MAPA_IZQUIERDA;
      intento_mover = true;
    } else if (bn::keypad::right_held()) {
      dx = 1;
      nueva_dir = MAPA_DERECHA;
      intento_mover = true;
    }

    if (intento_mover) {
      bool giro = (nueva_dir != j_dir);
      j_dir = nueva_dir;
      if (giro) {
        sala.jugador->set_tiles(bn::sprite_items::player.tiles_item(),
                                j_dir * 3);
        bool sigue_pulsado = true;
        for (int g = 0; g < 4; ++g) {
          random.update();
          bn::core::update();
          if ((j_dir == MAPA_ABAJO && !bn::keypad::down_held()) ||
              (j_dir == MAPA_ARRIBA && !bn::keypad::up_held()) ||
              (j_dir == MAPA_IZQUIERDA && !bn::keypad::left_held()) ||
              (j_dir == MAPA_DERECHA && !bn::keypad::right_held())) {
            sigue_pulsado = false;
            break;
          }
        }
        if (!sigue_pulsado) {
          continue;
        }
      }

      int dest_tx = j_tx + dx;
      int dest_ty = j_ty + dy;

      if (!casilla_bloqueada(dest_tx, dest_ty)) {
        // Movimiento GBA clásico: 16 frames a 1 px/frame
        int x_ini = tile_a_px_x(j_tx);
        int y_ini = tile_a_px_y(j_ty) - 8;
        int frame_paso = j_dir * 3 + (pie_alterno ? 2 : 1);
        pie_alterno = !pie_alterno;
        if (dy > 0) {
          sala.jugador->set_z_order(-dest_ty);
        }

        for (int f = 1; f <= 16; ++f) {
          int cur_x = x_ini + dx * f;
          int cur_y = y_ini + dy * f;
          sala.jugador->set_position(cur_x, cur_y);
          sala.jugador->set_tiles(
              bn::sprite_items::player.tiles_item(),
              (f <= 8) ? frame_paso : (j_dir * 3));
          random.update();
          bn::core::update();
        }
        j_tx = dest_tx;
        j_ty = dest_ty;
        sala.jugador->set_z_order(-j_ty);
        continue;
      } else {
        sala.jugador->set_tiles(bn::sprite_items::player.tiles_item(),
                                j_dir * 3);
      }
    }

    // 2. Interacción con botón A (NPC enfrente o mostrador de tienda)
    if (bn::keypad::a_pressed()) {
      int look_tx = j_tx;
      int look_ty = j_ty;
      if (j_dir == MAPA_ABAJO) {
        ++look_ty;
      } else if (j_dir == MAPA_ARRIBA) {
        --look_ty;
      } else if (j_dir == MAPA_IZQUIERDA) {
        --look_tx;
      } else {
        ++look_tx;
      }

      // Mostrador de tienda (tx=2..4, ty=2)
      if (look_ty == 2 && look_tx >= 2 && look_tx <= 4) {
        mostrar_dialogo_mapa("Vendedor: Bienvenido a la",
                             "Tienda de Sobres Golpe Fusion!");
        sala.liberar();
        abrir_tienda_sobres(progreso, random);
        sala.construir(j_tx, j_ty, j_dir, dir_npc1, dir_npc2, progreso);
      }
      // NPC 1: Novato Leo
      else if (look_tx == NPC1_TX && look_ty == NPC1_TY) {
        dir_npc1 = direccion_opuesta(j_dir);
        sala.npc1->set_tiles(bn::sprite_items::spr_npc_1.tiles_item(),
                             dir_npc1 * 3);
        mostrar_dialogo_mapa("Novato Leo: Mi mazo Meloetta",
                             "no perdera facilmente!");
        if (preguntar_si_no_mapa("Retar a Novato Leo? (+$300)")) {
          bn::vector<IdCarta, 60> deck_j =
              progreso.mazos[progreso.mazo_activo].construir_vector();
          bn::vector<IdCarta, 60> deck_o = construir_deck_npc_novato();
          sala.liberar();
          bool gano = combate(deck_j, deck_o, random);
          if (gano) {
            progreso.pokedolares += RECOMPENSA_VICTORIA_NPC;
            progreso.victorias++;
            progreso.guardar_sram();
          }
          sala.construir(j_tx, j_ty, j_dir, dir_npc1, dir_npc2, progreso);
          if (gano) {
            mostrar_dialogo_mapa("Novato Leo: Gran duelo!",
                                 "Recibiste $300 Pokedolares!");
          } else {
            mostrar_dialogo_mapa("Novato Leo: Buen intento!",
                                 "Vuelve cuando quieras.");
          }
        }
      }
      // NPC 2: Campeona Camila
      else if (look_tx == NPC2_TX && look_ty == NPC2_TY) {
        dir_npc2 = direccion_opuesta(j_dir);
        sala.npc2->set_tiles(bn::sprite_items::spr_npc_2.tiles_item(),
                             dir_npc2 * 3);
        mostrar_dialogo_mapa("Campeona Camila: Dominas el",
                             "poder de Mew VMAX?");
        if (preguntar_si_no_mapa("Retar a Camila? (+$300)")) {
          bn::vector<IdCarta, 60> deck_j =
              progreso.mazos[progreso.mazo_activo].construir_vector();
          bn::vector<IdCarta, 60> deck_o = construir_deck_npc_campeon();
          sala.liberar();
          bool gano = combate(deck_j, deck_o, random);
          if (gano) {
            progreso.pokedolares += RECOMPENSA_VICTORIA_NPC;
            progreso.victorias++;
            progreso.guardar_sram();
          }
          sala.construir(j_tx, j_ty, j_dir, dir_npc1, dir_npc2, progreso);
          if (gano) {
            mostrar_dialogo_mapa("Camila: Increible victoria!",
                                 "Recibiste $300 Pokedolares!");
          } else {
            mostrar_dialogo_mapa("Camila: Sigue mejorando tu",
                                 "mazo con sobres de la tienda!");
          }
        }
      }
    }

    // 3. Menú de pausa con START
    if (bn::keypad::start_pressed()) {
      int accion = abrir_menu_pausa_mapa(progreso);
      if (accion == 1) {
        sala.liberar();
        abrir_gestor_mazos(progreso);
        sala.construir(j_tx, j_ty, j_dir, dir_npc1, dir_npc2, progreso);
      } else if (accion == 2) {
        sala.liberar();
        abrir_inventario_cartas(progreso);
        sala.construir(j_tx, j_ty, j_dir, dir_npc1, dir_npc2, progreso);
      } else if (accion == 3) {
        sala.liberar();
        abrir_tienda_sobres(progreso, random);
        sala.construir(j_tx, j_ty, j_dir, dir_npc1, dir_npc2, progreso);
      } else if (accion == 4) {
        progreso.guardar_sram();
        mostrar_dialogo_mapa("Partida guardada en SRAM!");
      }
    }

    bn::core::update();
  }
}
