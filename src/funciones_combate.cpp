#include "funciones_combate.h"
#include "base_datos_cartas.h"
#include "funciones_cartas.h"
#include "funciones_cartas_full.h"
#include "funciones_mostrar_informacion.h"

#include "bn_affine_bg_builder.h"
#include "bn_affine_bg_items_pantalla_gris.h"
#include "bn_affine_bg_ptr.h"
#include "bn_blending.h"
#include "bn_color.h"
#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_log.h"
#include "bn_math.h"
#include "bn_rect_window.h"
#include "bn_regular_bg_items_informacion_cartas.h"
#include "bn_regular_bg_items_playmat.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_items_boton_usar.h"
#include "bn_sprite_items_carta_back.h"
#include "bn_sprite_items_coin.h"
#include "bn_sprite_items_flecha.h"
#include "bn_sprite_palette_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_string.h"
#include "bn_window.h"
#include "fuente_compacta.h"

namespace {

// Posiciones fijas del tablero
constexpr bn::fixed_point POS_TABLERO[19] = {
    // Jugador: [0] Activo, [1..5] Banca 1..5
    bn::fixed_point(30, 10), bn::fixed_point(-20, 36), bn::fixed_point(5, 36),
    bn::fixed_point(30, 36), bn::fixed_point(55, 36), bn::fixed_point(80, 36),

    // Oponente: [6] Activo, [7..11] Banca 1..5
    bn::fixed_point(30, -17), bn::fixed_point(-20, -41),
    bn::fixed_point(5, -41), bn::fixed_point(30, -41),
    bn::fixed_point(55, -41), bn::fixed_point(80, -41),

    // Decks [12, 13]
    bn::fixed_point(103, 11), bn::fixed_point(-41, -18),

    // Descartes [14, 15]
    bn::fixed_point(103, 37), bn::fixed_point(-41, -40),

    // Premios [16, 17]
    bn::fixed_point(-41, 13), bn::fixed_point(103, -19),

    // Estadio [18]
    bn::fixed_point(-20, -3)};

constexpr bn::fixed_point pos_slot_campo(uint8_t quien, int slot) {
  return POS_TABLERO[(quien == OPONENTE ? 6 : 0) + slot];
}

void wait_frames(int frames) {
  for (int i = 0; i < frames; ++i) {
    bn::core::update();
  }
}

void espera_a_soltado() {
  while (bn::keypad::a_held()) {
    bn::core::update();
  }
}

void espera_b_soltado() {
  while (bn::keypad::b_held()) {
    bn::core::update();
  }
}

// Ventana rectangular translucida usando pantalla_gris + hardware windowing
struct CajaFondoRect {
  bn::affine_bg_ptr gris;

  CajaFondoRect(bn::fixed top, bn::fixed left, bn::fixed bottom,
                bn::fixed right, bn::fixed alpha = 0.78)
      : gris(crear_gris()) {
    bn::blending::set_transparency_alpha(alpha);
    bn::window::outside().set_show_bg(gris, false);
    bn::rect_window win = bn::rect_window::internal();
    win.set_boundaries(top, left, bottom, right);
    win.set_show_bg(gris, true);
    win.set_show_sprites(true);
    win.set_show_blending(true);
  }

  ~CajaFondoRect() {
    bn::rect_window::internal().restore_boundaries();
    bn::window::outside().set_show_bg(gris, true);
    bn::blending::set_transparency_alpha(1.0);
  }

private:
  static bn::affine_bg_ptr crear_gris() {
    bn::affine_bg_builder builder(bn::affine_bg_items::pantalla_gris);
    builder.set_position(0, 0);
    builder.set_blending_enabled(true);
    bn::affine_bg_ptr bg = builder.build();
    bg.set_priority(1);
    return bg;
  }
};

} // namespace

void mostrar_anuncio(bn::string_view mensaje, int frames) {
  bn::vector<bn::sprite_ptr, 16> sprites;
  bn::sprite_text_generator text(fuente_compacta_sprite_font);
  text.set_center_alignment();
  text.set_bg_priority(0);

  int ancho = text.width(mensaje) + 16;
  if (ancho < 64) {
    ancho = 64;
  } else if (ancho > 228) {
    ancho = 228;
  }
  int mitad = ancho / 2;
  int cx = POS_TABLERO[0].x().integer();
  if (cx + mitad > 118) {
    cx = 118 - mitad;
  }
  if (cx - mitad < -118) {
    cx = -118 + mitad;
  }
  CajaFondoRect fondo(-10, cx - mitad, 10, cx + mitad);

  text.generate(cx, 0, mensaje, sprites);
  wait_frames(frames);
}

bool lanzar_moneda(bn::random &random) {
  bool es_cara = (random.get_int(0, 2) == 1);
  int cx = POS_TABLERO[0].x().integer();

  CajaFondoRect fondo(-28, cx - 32, 26, cx + 32);
  bn::optional<bn::sprite_palette_ptr> pal_moneda =
      bn::sprite_items::coin.palette_item().create_palette_optional();
  bn::optional<bn::sprite_ptr> moneda;
  if (pal_moneda.has_value()) {
    moneda = bn::sprite_items::coin.create_sprite_optional(cx, -4, 0);
  }
  if (moneda.has_value()) {
    moneda->set_bg_priority(0);
  }

  // 2 vueltas completas (16 pasos) + hasta el frame final (0 = Cara, 4 = Cruz)
  int frame_final = es_cara ? 0 : 4;
  int total_pasos = 16 + frame_final;
  for (int paso = 0; paso <= total_pasos; ++paso) {
    int frame = paso % 8;
    // Arco parabolico simple en Y: sube hasta -16 a mitad del giro y cae a -4
    int dist_centro = paso - total_pasos / 2;
    int max_dist = total_pasos / 2;
    int altura = 12 - (12 * dist_centro * dist_centro) / (max_dist * max_dist);
    if (moneda.has_value()) {
      moneda->set_tiles(bn::sprite_items::coin.tiles_item(), frame);
      moneda->set_position(cx, -4 - altura);
    }
    int espera = (paso < total_pasos - 4) ? 2 : 3;
    for (int f = 0; f < espera; ++f) {
      random.update();
      bn::core::update();
    }
  }

  bn::vector<bn::sprite_ptr, 8> texto;
  bn::sprite_text_generator text_gen(fuente_compacta_sprite_font);
  text_gen.set_center_alignment();
  text_gen.set_bg_priority(0);
  text_gen.generate(cx, 16, es_cara ? "Cara!" : "Cruz!", texto);
  wait_frames(40);
  return es_cara;
}

namespace {

BN_CONST bn::fixed distancia_puntos(bn::fixed_point p1, bn::fixed_point p2) {
  bn::fixed dx = p2.x() - p1.x();
  bn::fixed dy = p2.y() - p1.y();
  return bn::sqrt(dx * dx + dy * dy);
}

// Reorganiza horizontalmente los sprites de la mano
void reorganizar_mano(EstadoJugador &jug) {
  int n = jug.mano_sprites.size();
  if (n == 0) {
    return;
  }
  int separacion = (n > 10) ? 10 : ((n > 7) ? 14 : 18);
  int centro_x = POS_TABLERO[0].x().integer();
  int pos_inicial = centro_x - separacion * (n - 1) / 2;
  int y = (jug.quien == JUGADOR) ? 62 : -68;

  for (int i = 0; i < n; ++i) {
    jug.mano_sprites[i].set_position(pos_inicial + separacion * i, y);
  }
}

} // namespace

void agregar_a_mano(EstadoJugador &jug, IdCarta id) {
  if (jug.mano.full() || id == CARTA_NINGUNA) {
    return;
  }
  int y = (jug.quien == JUGADOR) ? 62 : -68;
  bool boca_abajo = (jug.quien == OPONENTE);
  jug.mano.push_back(id);
  jug.mano_sprites.push_back(crear_sprite_carta(id, 0, y, boca_abajo));
  reorganizar_mano(jug);
}

IdCarta quitar_de_mano(EstadoJugador &jug, int indice) {
  if (indice < 0 || indice >= jug.mano.size()) {
    return CARTA_NINGUNA;
  }
  IdCarta id = jug.mano[indice];
  jug.mano.erase(jug.mano.begin() + indice);
  jug.mano_sprites.erase(jug.mano_sprites.begin() + indice);
  reorganizar_mano(jug);
  return id;
}

void robar_cartas(EstadoJugador &jug, bn::sprite_ptr &sprite_tope_deck,
                  int cantidad) {
  bn::fixed x_ini = sprite_tope_deck.x();
  bn::fixed y_ini = sprite_tope_deck.y();
  int vel = (jug.quien == OPONENTE) ? -3 : 3;

  for (int c = 0; c < cantidad; ++c) {
    if (jug.deck.empty() || jug.mano.full()) {
      break;
    }
    for (int f = 0; f < 16; ++f) {
      sprite_tope_deck.set_x(sprite_tope_deck.x() + vel);
      bn::core::update();
    }
    sprite_tope_deck.set_position(x_ini, y_ini);

    IdCarta robada = jug.deck.back();
    jug.deck.pop_back();
    agregar_a_mano(jug, robada);
  }
  bn::core::update();
}

void colocar_basico_en_campo(EstadoJugador &jug, int slot, IdCarta id) {
  if (slot >= 0 && slot < 6) {
    jug.campo[slot].colocar_basico(id, pos_slot_campo(jug.quien, slot));
  }
}

namespace {

bool mano_tiene_basico(const EstadoJugador &jug) {
  for (IdCarta id : jug.mano) {
    if (obtener_info_carta(id).es_basico()) {
      return true;
    }
  }
  return false;
}

// Libera o reconstruye los sprites del tablero cuando se abre el visor L o el
// selector de mazo para no superar los 128 sprites OAM de la GBA
void ocultar_sprites_tablero(EstadoJugador &j1, EstadoJugador &j2,
                             bool ocultar) {
  auto actualizar_jugador = [ocultar](EstadoJugador &jug) {
    if (ocultar) {
      jug.mano_sprites.clear();
      jug.sprite_descarte.reset();
      for (SlotPokemon &slot : jug.campo) {
        slot.liberar_sprites();
      }
    } else {
      jug.mano_sprites.clear();
      int y = (jug.quien == JUGADOR) ? 62 : -68;
      bool boca_abajo = (jug.quien == OPONENTE);
      for (IdCarta id : jug.mano) {
        jug.mano_sprites.push_back(crear_sprite_carta(id, 0, y, boca_abajo));
      }
      reorganizar_mano(jug);
      for (int s = 0; s < 6; ++s) {
        jug.campo[s].reconstruir_sprites(pos_slot_campo(jug.quien, s));
      }
      jug.refrescar_sprite_descarte();
    }
  };

  actualizar_jugador(j1);
  actualizar_jugador(j2);
}

} // namespace

// Intercambia dos slots del campo (El activo con uno de banca)
void intercambiar_slots_campo(EstadoJugador &jug, int slot_a, int slot_b) {
  if (slot_a == slot_b || slot_a < 0 || slot_a >= 6 || slot_b < 0 ||
      slot_b >= 6) {
    return;
  }
  bn::swap(jug.campo[slot_a], jug.campo[slot_b]);
  // Al salir del puesto activo se limpian las condiciones especiales y bloqueos
  // de ataque
  if (slot_a == 0 || slot_b == 0) {
    jug.campo[slot_a].establecer_condicion_especial(NINGUNO);
    jug.campo[slot_b].establecer_condicion_especial(NINGUNO);
    jug.campo[slot_a].marcar_no_puede_atacar(false);
    jug.campo[slot_b].marcar_no_puede_atacar(false);
  }
  jug.campo[slot_a].actualizar_posicion_visual(
      pos_slot_campo(jug.quien, slot_a));
  jug.campo[slot_b].actualizar_posicion_visual(
      pos_slot_campo(jug.quien, slot_b));
}

// Cuando el Activo cae debilitado, manda sus cartas al descarte y promueve un
// Pokemon de banca (interactivo si es jugador humano y hay mas de 1 en banca)
void debilitar_slot(EstadoJugador &defensor, int slot_idx,
                    EstadoJugador &atacante, bn::sprite_ptr *flecha) {
  SlotPokemon &slot = defensor.campo[slot_idx];
  if (!slot.ocupado()) {
    return;
  }
  IdCarta id_caido = slot.id_carta();
  const InfoCarta &info = obtener_info_carta(id_caido);
  int premios_a_tomar = info.premios_al_caer > 0 ? info.premios_al_caer : 1;

  BN_LOG("[KO] ", info.nombre, " debilitado (slot=", slot_idx,
         ", premios=", premios_a_tomar, ")");
  slot.animar_ko();
  bn::string<48> msg = info.nombre;
  msg.append(" debilitado!");
  mostrar_anuncio(msg, 60);

  // Enviar cartas al descarte
  if (!defensor.descarte.full()) {
    defensor.descarte.push_back(id_caido);
  }
  if (slot.id_preevolucion() != CARTA_NINGUNA && !defensor.descarte.full()) {
    defensor.descarte.push_back(slot.id_preevolucion());
  }
  if (slot.id_herramienta() != CARTA_NINGUNA && !defensor.descarte.full()) {
    defensor.descarte.push_back(slot.id_herramienta());
  }
  for (uint8_t tipo_e : slot.obtener_energias()) {
    if (!defensor.descarte.full()) {
      defensor.descarte.push_back(tipo_e == GOLPE_FUSION ? ENERGIA_GOLPE_FUSION
                                                         : ENERGIA_PSIQUICA);
    }
  }
  slot.limpiar();
  defensor.refrescar_sprite_descarte();

  // El atacante toma sus premios
  for (int p = 0; p < premios_a_tomar && !atacante.premios.empty(); ++p) {
    IdCarta premio = atacante.premios.back();
    atacante.premios.pop_back();
    agregar_a_mano(atacante, premio);
  }

  // Si cayó el Activo (slot 0), promover un Pokémon de la banca
  if (slot_idx == 0 && defensor.cantidad_en_campo() > 0) {
    int banca_ocupados = 0;
    int primer_banca = -1;
    for (int i = 1; i < 6; ++i) {
      if (defensor.campo[i].ocupado()) {
        if (primer_banca == -1) {
          primer_banca = i;
        }
        ++banca_ocupados;
      }
    }
    if (defensor.quien == JUGADOR && flecha != nullptr && banca_ocupados > 1) {
      mostrar_anuncio("Elige nuevo Activo", 35);
      int elegido = seleccionar_slot_campo(defensor, atacante, *flecha,
                                           DE_JUEGO_J, true, nullptr, false);
      if (elegido > 0) {
        intercambiar_slots_campo(defensor, 0, elegido);
        return;
      }
    }
    if (primer_banca != -1) {
      intercambiar_slots_campo(defensor, 0, primer_banca);
    }
  }
}

// ============================================================================
// PIPELINE CENTRAL DE DAÑO Y EFECTOS ENCADENADOS (100% AGNOSTICO A LAS CARTAS)
// ============================================================================
int16_t
calcular_danho_ataque(const EstadoJugador &atacante, int slot_atacante_idx,
                      const EstadoJugador &defensor, int slot_defensor_idx,
                      IdCarta carta_que_define_ataque, int indice_ataque) {
  const SlotPokemon &slot_atk = atacante.campo[slot_atacante_idx];
  const SlotPokemon &slot_def = defensor.campo[slot_defensor_idx];
  const InfoCarta &info_atk_origen =
      obtener_info_carta(carta_que_define_ataque);
  const InfoCarta &info_pokemon_atk = obtener_info_carta(slot_atk.id_carta());
  const InfoCarta &info_def = obtener_info_carta(slot_def.id_carta());

  if (indice_ataque < 0 || indice_ataque >= info_atk_origen.num_ataques) {
    return 0;
  }

  const CostoAtaque &ataque = info_atk_origen.ataques[indice_ataque];
  ContextoAtaque ctx{atacante,
                     defensor,
                     slot_atacante_idx,
                     slot_defensor_idx,
                     int16_t(ataque.danho_base),
                     ataque.ignora_efectos_defensor};

  // 1. Efecto propio del ataque
  if (ataque.on_calcular_danho != nullptr) {
    ataque.on_calcular_danho(ctx);
  }

  if (ctx.danho <= 0) {
    return 0;
  }

  // 2. Modificadores del Atacante
  if (slot_atk.id_herramienta() != CARTA_NINGUNA) {
    const InfoCarta &info_tool = obtener_info_carta(slot_atk.id_herramienta());
    if (info_tool.on_modificar_ataque_propio != nullptr) {
      info_tool.on_modificar_ataque_propio(ctx);
    }
  }
  if (slot_defensor_idx == 0 && info_pokemon_atk.es_golpe_fusion() &&
      atacante.caramelos_energeticos_turno > 0) {
    ctx.danho += int16_t(30 * atacante.caramelos_energeticos_turno);
  }

  // 3. Debilidad y Resistencia
  if (slot_defensor_idx == 0) {
    if (info_def.debilidad != 0 &&
        info_def.debilidad == info_pokemon_atk.tipo2) {
      ctx.danho *= 2;
    }
    if (info_def.resistencia != 0 &&
        info_def.resistencia == info_pokemon_atk.tipo2) {
      ctx.danho -= 30;
    }
  }

  // 4. Habilidades Pasivas del Defensor en todo su campo
  if (!ctx.ignora_efectos_defensor) {
    IdCarta pasivas_aplicadas[6] = {CARTA_NINGUNA};
    int num_unicas = 0;

    for (int s = 0; s < 6; ++s) {
      if (!defensor.campo[s].ocupado()) {
        continue;
      }
      IdCarta id_s = defensor.campo[s].id_carta();
      const InfoCarta &info_s = obtener_info_carta(id_s);
      if (info_s.on_modificar_danho_recibido == nullptr) {
        continue;
      }
      if (info_s.pasiva_unica_por_campo) {
        bool ya_aplicada = false;
        for (int k = 0; k < num_unicas; ++k) {
          if (pasivas_aplicadas[k] == id_s) {
            ya_aplicada = true;
            break;
          }
        }
        if (ya_aplicada) {
          continue;
        }
        pasivas_aplicadas[num_unicas++] = id_s;
      }
      info_s.on_modificar_danho_recibido(ctx);
    }
  }

  return ctx.danho > 0 ? ctx.danho : 0;
}

namespace {

// Ejecuta un ataque completo con todos sus efectos secundarios
// Devuelve true si el ataque se ejecuto, false si el jugador cancelo
bool ejecutar_ataque(EstadoJugador &atacante, EstadoJugador &defensor,
                     int indice_ataque, bn::sprite_ptr &flecha,
                     bn::random &random) {
  SlotPokemon &slot_atk = atacante.campo[0];
  SlotPokemon &slot_def = defensor.campo[0];
  if (!slot_atk.ocupado() || !slot_def.ocupado()) {
    return false;
  }

  IdCarta id_atk = slot_atk.id_carta();
  IdCarta carta_origen_ataque = id_atk;
  int idx_ataque_real = indice_ataque;

  // Si el ataque delega/copia otro ataque, lo resuelve mediante su callback
  const CostoAtaque &ataque_base =
      obtener_info_carta(id_atk).ataques[indice_ataque];
  if (ataque_base.on_resolver_ataque != nullptr) {
    AtaqueResuelto resuelto = ataque_base.on_resolver_ataque(
        atacante, defensor, id_atk, indice_ataque, flecha);
    if (resuelto.carta_origen == CARTA_NINGUNA || resuelto.indice_ataque < 0) {
      return false;
    }
    carta_origen_ataque = resuelto.carta_origen;
    idx_ataque_real = resuelto.indice_ataque;
  }

  const InfoCarta &info_origen = obtener_info_carta(carta_origen_ataque);
  const CostoAtaque &ataque_ejecutado = info_origen.ataques[idx_ataque_real];

  bn::string<48> anuncio_atk = obtener_info_carta(id_atk).nombre;
  anuncio_atk.append(": ");
  anuncio_atk.append(ataque_ejecutado.nombre_ataque);
  mostrar_anuncio(anuncio_atk, 55);

  // Calcular y aplicar daño pasando por todo el Pipeline
  int16_t danho = calcular_danho_ataque(atacante, 0, defensor, 0,
                                        carta_origen_ataque, idx_ataque_real);
  BN_LOG("[ATAQUE] ", obtener_info_carta(id_atk).nombre, " usa ",
         ataque_ejecutado.nombre_ataque, " (danho=", danho, ")");
  if (danho > 0) {
    slot_def.recibir_danho(danho);
    bn::string<32> msg_d = "-";
    msg_d.append(bn::to_string<16>(danho));
    msg_d.append(" PS a ");
    msg_d.append(obtener_info_carta(slot_def.id_carta()).nombre);
    mostrar_anuncio(msg_d, 50);
  }

  // Efecto secundario / post-ataque definido en la carta
  if (ataque_ejecutado.on_post_ataque != nullptr) {
    ataque_ejecutado.on_post_ataque(atacante, defensor, 0, flecha, random);
  }
  if (ataque_ejecutado.bloquea_proximo_turno && slot_atk.ocupado()) {
    slot_atk.marcar_no_puede_atacar(true);
  }

  // Verificar si el defensor cayó debilitado
  if (slot_def.ocupado() && slot_def.obtener_ps_restantes() <= 0) {
    debilitar_slot(defensor, 0, atacante, &flecha);
  }
  return true;
}

// ====================================
// NAVEGACIÓN DEL CURSOR EN EL TABLERO
// ====================================
bn::fixed_point mas_cercano(bn::fixed_point actual, const EstadoJugador &j_hum,
                            const EstadoJugador &j_opo, int direccion) {
  bn::fixed_point optimo = actual;
  bn::fixed distancia_menor = 1000;

  switch (direccion) {
  case ARRIBA: {
    if (actual.y() == -68) {
      return actual;
    }
    if (actual.y() == -41 && !j_opo.mano_sprites.empty()) {
      for (const bn::sprite_ptr &temp : j_opo.mano_sprites) {
        bn::fixed_point p = temp.position();
        bn::fixed d = distancia_puntos(p, actual);
        if (d < distancia_menor) {
          optimo = p;
          distancia_menor = d;
        }
      }
    } else {
      for (const bn::fixed_point &temp : POS_TABLERO) {
        if (temp.y() < actual.y() && !(actual == temp)) {
          bn::fixed d = distancia_puntos(temp, actual);
          if (d < distancia_menor) {
            optimo = temp;
            distancia_menor = d;
          }
        }
      }
    }
    return optimo;
  }
  case ABAJO: {
    if (actual.y() == 62) {
      return actual;
    }
    if (actual.y() == 36 && !j_hum.mano_sprites.empty()) {
      for (const bn::sprite_ptr &temp : j_hum.mano_sprites) {
        bn::fixed_point p = temp.position();
        bn::fixed d = distancia_puntos(p, actual);
        if (d < distancia_menor) {
          optimo = p;
          distancia_menor = d;
        }
      }
    } else {
      for (const bn::fixed_point &temp : POS_TABLERO) {
        if (temp.y() > actual.y() && !(actual == temp)) {
          bn::fixed d = distancia_puntos(temp, actual);
          if (d < distancia_menor) {
            optimo = temp;
            distancia_menor = d;
          }
        }
      }
    }
    return optimo;
  }
  case DERECHA: {
    if (actual.y() == 62) {
      for (int i = 0; i < j_hum.mano_sprites.size(); ++i) {
        if (j_hum.mano_sprites[i].x() > actual.x()) {
          return j_hum.mano_sprites[i].position();
        }
      }
      return actual;
    }
    if (actual.y() == -68) {
      for (int i = 0; i < j_opo.mano_sprites.size(); ++i) {
        if (j_opo.mano_sprites[i].x() > actual.x()) {
          return j_opo.mano_sprites[i].position();
        }
      }
      return actual;
    }
    for (const bn::fixed_point &temp : POS_TABLERO) {
      if (temp.x() > actual.x() && !(actual == temp)) {
        bn::fixed d = distancia_puntos(temp, actual);
        if (d < distancia_menor) {
          optimo = temp;
          distancia_menor = d;
        }
      }
    }
    return optimo;
  }
  case IZQUIERDA: {
    if (actual.y() == 62) {
      for (int i = j_hum.mano_sprites.size() - 1; i >= 0; --i) {
        if (j_hum.mano_sprites[i].x() < actual.x()) {
          return j_hum.mano_sprites[i].position();
        }
      }
      return actual;
    }
    if (actual.y() == -68) {
      for (int i = j_opo.mano_sprites.size() - 1; i >= 0; --i) {
        if (j_opo.mano_sprites[i].x() < actual.x()) {
          return j_opo.mano_sprites[i].position();
        }
      }
      return actual;
    }
    for (const bn::fixed_point &temp : POS_TABLERO) {
      if (temp.x() < actual.x() && !(actual == temp)) {
        bn::fixed d = distancia_puntos(temp, actual);
        if (d < distancia_menor) {
          optimo = temp;
          distancia_menor = d;
        }
      }
    }
    return optimo;
  }
  default:
    return actual;
  }
}

// ============================================================================
// IDENTIFICACIÓN DE QUÉ CARTA / SLOT ESTÁ BAJO LA FLECHA
// ============================================================================
struct InfoSeleccionCursor {
  IdCarta carta = CARTA_NINGUNA;
  int indice_mano_j = -1;
  int slot_campo_j = -1;
  int slot_campo_o = -1;
  bool es_mano_oponente = false;
  int8_t zona_contador = -1; // 12=Deck J, 13=Deck O, 16=Premios J, 17=Premios O
};

InfoSeleccionCursor obtener_carta_bajo_flecha(bn::fixed_point pos_flecha,
                                              const EstadoJugador &j_hum,
                                              const EstadoJugador &j_opo,
                                              IdCarta estadio_activo) {
  InfoSeleccionCursor res;

  // 1. Mano del jugador
  if (pos_flecha.y() == 62) {
    for (int i = 0; i < j_hum.mano_sprites.size(); ++i) {
      if (j_hum.mano_sprites[i].position() == pos_flecha) {
        res.carta = j_hum.mano[i];
        res.indice_mano_j = i;
        return res;
      }
    }
  }

  // 2. Mano del oponente (boca abajo: no revelar carta con L)
  if (pos_flecha.y() == -68) {
    res.es_mano_oponente = true;
    return res;
  }

  // 3. Campo del jugador (slots 0..5)
  for (int s = 0; s < 6; ++s) {
    if (pos_flecha == POS_TABLERO[s] && j_hum.campo[s].ocupado()) {
      res.carta = j_hum.campo[s].id_carta();
      res.slot_campo_j = s;
      return res;
    }
  }

  // 4. Campo del oponente (slots 0..5 -> POS_TABLERO[6..11])
  for (int s = 0; s < 6; ++s) {
    if (pos_flecha == POS_TABLERO[6 + s] && j_opo.campo[s].ocupado()) {
      res.carta = j_opo.campo[s].id_carta();
      res.slot_campo_o = s;
      return res;
    }
  }

  // 5. Descartes
  if (pos_flecha == POS_TABLERO[14] && !j_hum.descarte.empty()) {
    res.carta = j_hum.descarte.back();
    return res;
  }
  if (pos_flecha == POS_TABLERO[15] && !j_opo.descarte.empty()) {
    res.carta = j_opo.descarte.back();
    return res;
  }

  // 6. Estadio
  if (pos_flecha == POS_TABLERO[18] && estadio_activo != CARTA_NINGUNA) {
    res.carta = estadio_activo;
    return res;
  }

  // 7. Decks y Premios (para mostrar su contador inmediatamente)
  if (pos_flecha == POS_TABLERO[12]) {
    res.zona_contador = 12;
  } else if (pos_flecha == POS_TABLERO[13]) {
    res.zona_contador = 13;
  } else if (pos_flecha == POS_TABLERO[16]) {
    res.zona_contador = 16;
  } else if (pos_flecha == POS_TABLERO[17]) {
    res.zona_contador = 17;
  }

  return res;
}

const char *abreviar_energia(uint8_t tipo) {
  switch (tipo) {
  case AGUA:
    return "Ag";
  case DRAGON:
    return "Dr";
  case ELECTRICO:
    return "El";
  case FUEGO:
    return "Fu";
  case LUCHA:
    return "Lu";
  case METAL:
    return "Me";
  case PLANTA:
    return "Pl";
  case PSIQUICO:
    return "Ps";
  case SINIESTRO:
    return "Si";
  case GOLPE_FUSION:
    return "GF";
  default:
    return "In";
  }
}

bn::string<32> formatear_energias_slot(const SlotPokemon &slot) {
  const auto &energias = slot.obtener_energias();
  if (energias.empty()) {
    return "";
  }
  bn::vector<uint8_t, 11> tipos;
  bn::vector<int, 11> conteos;
  for (uint8_t t : energias) {
    int idx = -1;
    for (int i = 0; i < tipos.size(); ++i) {
      if (tipos[i] == t) {
        idx = i;
        break;
      }
    }
    if (idx == -1) {
      tipos.push_back(t);
      conteos.push_back(1);
    } else {
      conteos[idx]++;
    }
  }

  bn::string<32> res = "En:";
  for (int i = 0; i < tipos.size(); ++i) {
    if (i > 0) {
      res.append(" ");
    }
    res.append(bn::to_string<4>(conteos[i]));
    res.append(abreviar_energia(tipos[i]));
  }
  return res;
}

const char *abreviar_condicion(uint8_t cond) {
  switch (cond) {
  case CONFUNDIDO:
    return "CONF";
  case DORMIDO:
    return "DORM";
  case ENVENENADO:
    return "ENV";
  case PARALIZADO:
    return "PAR";
  case QUEMADO:
    return "QUEM";
  default:
    return "";
  }
}

bn::string<32> ajustar_ancho_texto(const bn::sprite_text_generator &text_gen,
                                   bn::string_view texto, int max_ancho) {
  bn::string<32> res;
  int i = 0;
  int total = texto.size();
  while (i < total) {
    uint8_t b = static_cast<uint8_t>(texto[i]);
    int len = 1;
    if ((b & 0xE0) == 0xC0) {
      len = 2;
    } else if ((b & 0xF0) == 0xE0) {
      len = 3;
    } else if ((b & 0xF8) == 0xF0) {
      len = 4;
    }
    if (i + len > total || res.size() + len > res.max_size()) {
      break;
    }
    int prev_size = res.size();
    for (int k = 0; k < len; ++k) {
      res.push_back(texto[i + k]);
    }
    if (text_gen.width(res) > max_ancho) {
      res.resize(prev_size);
      break;
    }
    i += len;
  }
  return res;
}

struct VistaPreviaLateral {
  bn::vector<bn::sprite_ptr, 4> carta;
  bn::vector<bn::sprite_ptr, 24> texto;

  void limpiar() {
    carta.clear();
    texto.clear();
  }

  void actualizar(const InfoSeleccionCursor &info, const EstadoJugador &j_hum,
                  const EstadoJugador &j_opo) {
    limpiar();

    bn::sprite_text_generator text_gen(fuente_compacta_sprite_font);
    text_gen.set_left_alignment();

    constexpr int X_TEXTO = -118;
    constexpr int MAX_ANCHO = 62;
    int y = 16;

    const SlotPokemon *slot = nullptr;
    if (info.slot_campo_j != -1) {
      slot = &j_hum.campo[info.slot_campo_j];
    } else if (info.slot_campo_o != -1) {
      slot = &j_opo.campo[info.slot_campo_o];
    }

    if (slot != nullptr && slot->ocupado()) {
      IdCarta id = slot->id_carta();
      carta = dibuja_carta_full(id, -87, -103);

      bn::string<32> nombre = ajustar_ancho_texto(
          text_gen, obtener_info_carta(id).nombre, MAX_ANCHO);
      text_gen.generate(X_TEXTO, y, nombre, texto);
      y += 9;

      bn::string<24> ps = "PS ";
      ps.append(bn::to_string<8>(slot->obtener_ps_restantes()));
      ps.append("/");
      ps.append(bn::to_string<8>(slot->obtener_ps_maximos()));
      text_gen.generate(X_TEXTO, y, ps, texto);
      y += 9;

      if (!slot->obtener_energias().empty()) {
        bn::string<32> en_txt = formatear_energias_slot(*slot);
        text_gen.generate(X_TEXTO, y,
                          ajustar_ancho_texto(text_gen, en_txt, MAX_ANCHO),
                          texto);
        y += 9;
      }

      const InfoCarta &info_carta = obtener_info_carta(id);
      if (info_carta.on_habilidad_activa != nullptr) {
        if (slot->uso_habilidad()) {
          bn::vector<bn::sprite_ptr, 4> hab_sprites;
          text_gen.generate(X_TEXTO, y, "Hab:Usada", hab_sprites);
          bn::optional<bn::sprite_palette_ptr> pal_roja =
              bn::sprite_items::fuente_compacta.palette_item()
                  .create_new_palette_optional();
          if (pal_roja.has_value()) {
            pal_roja->set_color(14, bn::color(31, 7, 7));
            for (bn::sprite_ptr &s : hab_sprites) {
              s.set_palette(*pal_roja);
            }
          }
          for (bn::sprite_ptr &s : hab_sprites) {
            if (!texto.full()) {
              texto.push_back(bn::move(s));
            }
          }
        } else {
          text_gen.generate(X_TEXTO, y, "Hab:Lista", texto);
        }
        y += 9;
      }

      uint8_t cond = slot->obtener_condicion_especial();
      if (cond != NINGUNO) {
        bn::string<16> est = "Est:";
        est.append(abreviar_condicion(cond));
        text_gen.generate(X_TEXTO, y, est, texto);
        y += 9;
      }

      IdCarta tool = slot->id_herramienta();
      if (tool != CARTA_NINGUNA) {
        bn::string<32> h_txt = "H:";
        h_txt.append(obtener_info_carta(tool).nombre);
        text_gen.generate(X_TEXTO, y,
                          ajustar_ancho_texto(text_gen, h_txt, MAX_ANCHO),
                          texto);
      }
      return;
    }

    if (info.carta != CARTA_NINGUNA) {
      carta = dibuja_carta_full(info.carta, -87, -103);
      bn::string_view nombre_full = obtener_info_carta(info.carta).nombre;
      bn::string<32> linea1 =
          ajustar_ancho_texto(text_gen, nombre_full, MAX_ANCHO);
      if (linea1.size() < nombre_full.size()) {
        int espacio = -1;
        for (int i = linea1.size() - 1; i > 0; --i) {
          if (linea1[i] == ' ') {
            espacio = i;
            break;
          }
        }
        if (espacio > 0) {
          bn::string<32> l1;
          for (int i = 0; i < espacio; ++i) {
            l1.push_back(nombre_full[i]);
          }
          text_gen.generate(X_TEXTO, y, l1, texto);
          bn::string_view resto = nombre_full.substr(espacio + 1);
          text_gen.generate(X_TEXTO, y + 9,
                            ajustar_ancho_texto(text_gen, resto, MAX_ANCHO),
                            texto);
        } else {
          text_gen.generate(X_TEXTO, y, linea1, texto);
          bn::string_view resto = nombre_full.substr(linea1.size());
          text_gen.generate(X_TEXTO, y + 9,
                            ajustar_ancho_texto(text_gen, resto, MAX_ANCHO),
                            texto);
        }
      } else {
        text_gen.generate(X_TEXTO, y, linea1, texto);
      }
      return;
    }

    if (info.es_mano_oponente) {
      text_gen.generate(X_TEXTO, y, "Mano", texto);
      text_gen.generate(X_TEXTO, y + 9, "del Rival", texto);
      return;
    }

    if (info.zona_contador != -1) {
      const char *titulo_z = "";
      int cantidad = 0;
      if (info.zona_contador == 12) {
        titulo_z = "Tu Mazo";
        cantidad = j_hum.deck.size();
      } else if (info.zona_contador == 13) {
        titulo_z = "Mazo Rival";
        cantidad = j_opo.deck.size();
      } else if (info.zona_contador == 16) {
        titulo_z = "Tus Premios";
        cantidad = j_hum.premios.size();
      } else if (info.zona_contador == 17) {
        titulo_z = "Premios Riv.";
        cantidad = j_opo.premios.size();
      }
      bn::string<24> cant_txt = bn::to_string<8>(cantidad);
      cant_txt.append(cantidad == 1 ? " carta" : " cartas");
      text_gen.generate(X_TEXTO, y, titulo_z, texto);
      text_gen.generate(X_TEXTO, y + 9, cant_txt, texto);
    }
  }
};

bn::fixed_point reubicar_flecha_a_carta_cercana(bn::fixed_point actual,
                                                const EstadoJugador &j_hum,
                                                const EstadoJugador &j_opo,
                                                IdCarta estadio_activo) {
  InfoSeleccionCursor cur =
      obtener_carta_bajo_flecha(actual, j_hum, j_opo, estadio_activo);
  if (cur.carta != CARTA_NINGUNA) {
    return actual;
  }

  bn::fixed_point mejor = POS_TABLERO[0];
  bn::fixed dist_min = 10000;
  auto evaluar = [&](bn::fixed_point p) {
    bn::fixed d = distancia_puntos(p, actual);
    if (d < dist_min) {
      dist_min = d;
      mejor = p;
    }
  };

  for (const bn::sprite_ptr &s : j_hum.mano_sprites) {
    evaluar(s.position());
  }
  for (int s = 0; s < 6; ++s) {
    if (j_hum.campo[s].ocupado()) {
      evaluar(POS_TABLERO[s]);
    }
    if (j_opo.campo[s].ocupado()) {
      evaluar(POS_TABLERO[6 + s]);
    }
  }
  if (estadio_activo != CARTA_NINGUNA) {
    evaluar(POS_TABLERO[18]);
  }
  return mejor;
}

} // namespace

// ============================================================================
// SELECTORES INTERACTIVOS (CAMPO, MAZO, MANO, ATAQUES Y CONFIRMACION)
// ============================================================================
int seleccionar_slot_campo(EstadoJugador &j_hum, EstadoJugador &j_opo,
                           bn::sprite_ptr &flecha, int condicion,
                           bool solo_banca, FnFiltroSlot filtro,
                           bool permitir_cancelar, int slot_excluido,
                           bn::string_view titulo) {
  espera_a_soltado();

  bn::fixed_point pos_inicial = flecha.position();
  int inicio = solo_banca ? 1 : 0;
  const EstadoJugador &campo_eval =
      (condicion == DE_JUEGO_O) ? j_opo : j_hum;
  int idx_inicio = (condicion == DE_JUEGO_O) ? (6 + inicio) : inicio;
  for (int s = inicio; s < 6; ++s) {
    if (s != slot_excluido && campo_eval.campo[s].ocupado() &&
        (filtro == nullptr || filtro(campo_eval.campo[s]))) {
      idx_inicio = (condicion == DE_JUEGO_O) ? (6 + s) : s;
      break;
    }
  }
  flecha.set_position(POS_TABLERO[idx_inicio]);

  bool flecha_era_visible = flecha.visible();
  flecha.set_visible(true);
  BN_LOG("[SELECTOR_CAMPO] Esperando seleccion del jugador (condicion=",
         condicion, ", solo_banca=", solo_banca, ")");

  flecha.set_scale(1.25);

  bn::optional<CajaFondoRect> fondo_titulo;
  bn::vector<bn::sprite_ptr, 16> titulo_sprites;
  auto mostrar_titulo = [&]() {
    if (titulo.empty()) {
      return;
    }
    bn::sprite_text_generator text_t(fuente_compacta_sprite_font);
    text_t.set_center_alignment();
    text_t.set_bg_priority(0);
    int ancho = text_t.width(titulo) + 16;
    if (ancho < 64) {
      ancho = 64;
    } else if (ancho > 228) {
      ancho = 228;
    }
    int mitad = ancho / 2;
    int cx = POS_TABLERO[0].x().integer();
    if (cx + mitad > 118) {
      cx = 118 - mitad;
    }
    if (cx - mitad < -118) {
      cx = -118 + mitad;
    }
    fondo_titulo.emplace(-12, cx - mitad, 6, cx + mitad);
    text_t.generate(cx, -3, titulo, titulo_sprites);
  };
  mostrar_titulo();

  VistaPreviaLateral vista_previa;
  bool actualizado = true;

  while (true) {
    if (permitir_cancelar && bn::keypad::b_pressed()) {
      espera_b_soltado();
      vista_previa.limpiar();
      flecha.set_position(pos_inicial);
      flecha.set_scale(1.0);
      flecha.set_visible(flecha_era_visible);
      return -1;
    }

    if (bn::keypad::up_pressed()) {
      flecha.set_position(mas_cercano(flecha.position(), j_hum, j_opo, ARRIBA));
      actualizado = true;
    } else if (bn::keypad::down_pressed()) {
      flecha.set_position(mas_cercano(flecha.position(), j_hum, j_opo, ABAJO));
      actualizado = true;
    } else if (bn::keypad::right_pressed()) {
      flecha.set_position(
          mas_cercano(flecha.position(), j_hum, j_opo, DERECHA));
      actualizado = true;
    } else if (bn::keypad::left_pressed()) {
      flecha.set_position(
          mas_cercano(flecha.position(), j_hum, j_opo, IZQUIERDA));
      actualizado = true;
    }

    if (actualizado) {
      InfoSeleccionCursor info_cur = obtener_carta_bajo_flecha(
          flecha.position(), j_hum, j_opo, CARTA_NINGUNA);
      vista_previa.actualizar(info_cur, j_hum, j_opo);
      actualizado = false;
    }

    if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      int offset_pos = (condicion == DE_JUEGO_O) ? 6 : 0;
      for (int s = inicio; s < 6; ++s) {
        if (flecha.position() == POS_TABLERO[offset_pos + s] &&
            campo_eval.campo[s].ocupado()) {
          if (s != slot_excluido &&
              (filtro == nullptr || filtro(campo_eval.campo[s]))) {
            vista_previa.limpiar();
            flecha.set_scale(1.0);
            flecha.set_position(POS_TABLERO[0]);
            flecha.set_visible(flecha_era_visible);
            return s;
          }
          vista_previa.limpiar();
          titulo_sprites.clear();
          fondo_titulo.reset();
          mostrar_anuncio("Objetivo no valido", 35);
          mostrar_titulo();
          actualizado = true;
          break;
        }
      }
    }

    bn::core::update();
  }
}

int elegir_objetivo_campo(EstadoJugador &quien_decide, EstadoJugador &objetivo,
                          bn::sprite_ptr &flecha, int condicion,
                          bool solo_banca, FnFiltroSlot filtro,
                          bool permitir_cancelar, int slot_excluido,
                          bn::string_view titulo) {
  if (quien_decide.quien == JUGADOR) {
    return seleccionar_slot_campo(quien_decide, objetivo, flecha, condicion,
                                  solo_banca, filtro, permitir_cancelar,
                                  slot_excluido, titulo);
  }
  const EstadoJugador &campo_eval =
      (condicion == DE_JUEGO_O) ? objetivo : quien_decide;
  int inicio = solo_banca ? 1 : 0;
  for (int s = inicio; s < 6; ++s) {
    if (s != slot_excluido && campo_eval.campo[s].ocupado() &&
        (filtro == nullptr || filtro(campo_eval.campo[s]))) {
      return s;
    }
  }
  return -1;
}

int elegir_carta_deck(EstadoJugador &quien_decide, EstadoJugador &otro,
                      bn::sprite_ptr &flecha, FnFiltroCarta filtro,
                      bn::string_view titulo, bool permitir_cancelar) {
  if (quien_decide.deck.empty()) {
    if (quien_decide.quien == JUGADOR) {
      mostrar_anuncio("Mazo vacio", 45);
    }
    return -1;
  }

  bn::vector<int, 60> validos;
  for (int i = 0; i < quien_decide.deck.size(); ++i) {
    const InfoCarta &info = obtener_info_carta(quien_decide.deck[i]);
    if (filtro == nullptr || filtro(info)) {
      validos.push_back(i);
    }
  }

  if (quien_decide.quien == OPONENTE) {
    if (validos.empty()) {
      return -1;
    }
    bool tiene_mew_v = false;
    for (int s = 0; s < 6; ++s) {
      if (quien_decide.campo[s].id_carta() == MEW_V) {
        tiene_mew_v = true;
        break;
      }
    }
    for (int idx : validos) {
      IdCarta id = quien_decide.deck[idx];
      if ((tiene_mew_v && id == MEW_VMAX) ||
          (!tiene_mew_v && (id == MEW_V || id == GENESECT_V))) {
        return idx;
      }
    }
    return validos[0];
  }

  espera_a_soltado();
  espera_b_soltado();

  bool flecha_era_visible = flecha.visible();
  flecha.set_visible(false);
  ocultar_sprites_tablero(quien_decide, otro, true);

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

  bn::optional<bn::sprite_palette_ptr> pal_no_valida =
      bn::sprite_items::fuente_compacta.palette_item()
          .create_new_palette_optional();
  if (pal_no_valida.has_value()) {
    pal_no_valida->set_color(14, bn::color(16, 16, 16));
  }

  bn::vector<bn::sprite_ptr, 4> preview_sprites;
  bn::vector<bn::sprite_ptr, 48> list_sprites;
  int total_deck = quien_decide.deck.size();
  int cursor = validos.empty() ? 0 : validos[0];
  int scroll = 0;
  constexpr int MAX_VISIBLES = 6;
  bool puede_cancelar = permitir_cancelar || validos.empty();
  bool redibujar = true;

  auto es_carta_valida = [&](int idx_deck) {
    if (filtro == nullptr) {
      return true;
    }
    return filtro(obtener_info_carta(quien_decide.deck[idx_deck]));
  };

  while (true) {
    if (redibujar) {
      preview_sprites.clear();
      list_sprites.clear();

      if (cursor < scroll) {
        scroll = cursor;
      } else if (cursor >= scroll + MAX_VISIBLES) {
        scroll = cursor - MAX_VISIBLES + 1;
      }

      IdCarta id_actual = quien_decide.deck[cursor];
      preview_sprites = dibuja_carta_full(id_actual, -60, -70);
      for (bn::sprite_ptr &s : preview_sprites) {
        s.set_bg_priority(1);
      }

      text_gen.generate(-6, -74, titulo, list_sprites);

      bn::string<24> contador = bn::to_string<8>(cursor + 1);
      contador.append("/");
      contador.append(bn::to_string<8>(total_deck));
      if (validos.empty()) {
        contador.append(" (0 val)");
      }
      text_gen.generate(-6, -60, contador, list_sprites);

      int fin = scroll + MAX_VISIBLES;
      if (fin > total_deck) {
        fin = total_deck;
      }
      int y_lista = -40;
      for (int i = scroll; i < fin; ++i) {
        IdCarta id_item = quien_decide.deck[i];
        bool valida = es_carta_valida(i);
        bn::string<32> linea = (i == cursor) ? "> " : "  ";
        linea.append(obtener_info_carta(id_item).nombre);
        if (list_sprites.size() < 42) {
          int ini_idx = list_sprites.size();
          text_gen.generate(-6, y_lista, linea, list_sprites);
          if (!valida && pal_no_valida.has_value()) {
            for (int k = ini_idx; k < list_sprites.size(); ++k) {
              list_sprites[k].set_palette(*pal_no_valida);
            }
          }
        }
        y_lista += 14;
      }

      if (list_sprites.size() < 46) {
        text_gen.generate(-6, 62,
                          puede_cancelar ? "A:Ok B:No L:Info"
                                         : "A:Elegir  L:Info",
                          list_sprites);
      }
      redibujar = false;
    }

    if (bn::keypad::down_pressed()) {
      cursor = (cursor + 1) % total_deck;
      redibujar = true;
    } else if (bn::keypad::up_pressed()) {
      cursor = (cursor - 1 + total_deck) % total_deck;
      redibujar = true;
    } else if (bn::keypad::right_pressed() && !validos.empty()) {
      int siguiente = validos[0];
      for (int idx : validos) {
        if (idx > cursor) {
          siguiente = idx;
          break;
        }
      }
      cursor = siguiente;
      redibujar = true;
    } else if (bn::keypad::left_pressed() && !validos.empty()) {
      int anterior = validos.back();
      for (int i = validos.size() - 1; i >= 0; --i) {
        if (validos[i] < cursor) {
          anterior = validos[i];
          break;
        }
      }
      cursor = anterior;
      redibujar = true;
    } else if (bn::keypad::l_pressed()) {
      IdCarta id_actual = quien_decide.deck[cursor];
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
    } else if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      if (es_carta_valida(cursor)) {
        preview_sprites.clear();
        list_sprites.clear();
        bg_gris.reset();
        bg_info.reset();
        ocultar_sprites_tablero(quien_decide, otro, false);
        flecha.set_visible(flecha_era_visible);
        return cursor;
      }
      preview_sprites.clear();
      list_sprites.clear();
      bg_gris.reset();
      bg_info.reset();
      mostrar_anuncio("Carta no valida", 35);
      bg_info = bn::regular_bg_items::informacion_cartas.create_bg(0, 0);
      bg_info->set_priority(1);
      bn::blending::set_transparency_alpha(0.6);
      bn::affine_bg_builder b_re(bn::affine_bg_items::pantalla_gris);
      b_re.set_position(0, 0);
      b_re.set_blending_enabled(true);
      bg_gris = b_re.build();
      bg_gris->set_priority(2);
      redibujar = true;
    } else if (puede_cancelar && bn::keypad::b_pressed()) {
      espera_b_soltado();
      preview_sprites.clear();
      list_sprites.clear();
      bg_gris.reset();
      bg_info.reset();
      ocultar_sprites_tablero(quien_decide, otro, false);
      flecha.set_visible(flecha_era_visible);
      return -1;
    }

    bn::core::update();
  }
}

void explorar_lista_cartas(const bn::vector<IdCarta, 60> &lista,
                           EstadoJugador &j_hum, EstadoJugador &j_opo,
                           bn::sprite_ptr &flecha, bn::string_view titulo) {
  if (lista.empty()) {
    mostrar_anuncio("Descarte vacio", 35);
    return;
  }

  espera_a_soltado();
  espera_b_soltado();

  bool flecha_era_visible = flecha.visible();
  flecha.set_visible(false);
  ocultar_sprites_tablero(j_hum, j_opo, true);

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
  bn::vector<bn::sprite_ptr, 48> list_sprites;
  int total = lista.size();
  // Mostramos de la más reciente (arriba de la pila) hacia abajo
  int cursor = 0;
  int scroll = 0;
  constexpr int MAX_VISIBLES = 6;
  bool redibujar = true;

  while (true) {
    if (redibujar) {
      preview_sprites.clear();
      list_sprites.clear();

      if (cursor < scroll) {
        scroll = cursor;
      } else if (cursor >= scroll + MAX_VISIBLES) {
        scroll = cursor - MAX_VISIBLES + 1;
      }

      IdCarta id_actual = lista[total - 1 - cursor];
      preview_sprites = dibuja_carta_full(id_actual, -60, -70);
      for (bn::sprite_ptr &s : preview_sprites) {
        s.set_bg_priority(1);
      }

      text_gen.generate(-6, -74, titulo, list_sprites);

      bn::string<24> contador = bn::to_string<8>(cursor + 1);
      contador.append("/");
      contador.append(bn::to_string<8>(total));
      text_gen.generate(-6, -60, contador, list_sprites);

      int fin = scroll + MAX_VISIBLES;
      if (fin > total) {
        fin = total;
      }
      int y_lista = -40;
      for (int i = scroll; i < fin; ++i) {
        IdCarta id_item = lista[total - 1 - i];
        bn::string<32> linea = (i == cursor) ? "> " : "  ";
        linea.append(obtener_info_carta(id_item).nombre);
        if (list_sprites.size() < 42) {
          text_gen.generate(-6, y_lista, linea, list_sprites);
        }
        y_lista += 14;
      }

      if (list_sprites.size() < 46) {
        text_gen.generate(-6, 62, "L:Info   B:Salir", list_sprites);
      }
      redibujar = false;
    }

    if (bn::keypad::down_pressed() || bn::keypad::right_pressed()) {
      cursor = (cursor + 1) % total;
      redibujar = true;
    } else if (bn::keypad::up_pressed() || bn::keypad::left_pressed()) {
      cursor = (cursor - 1 + total) % total;
      redibujar = true;
    } else if (bn::keypad::l_pressed()) {
      IdCarta id_actual = lista[total - 1 - cursor];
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
    } else if (bn::keypad::b_pressed()) {
      espera_b_soltado();
      preview_sprites.clear();
      list_sprites.clear();
      bg_gris.reset();
      bg_info.reset();
      ocultar_sprites_tablero(j_hum, j_opo, false);
      flecha.set_visible(flecha_era_visible);
      return;
    }

    bn::core::update();
  }
}

int elegir_carta_mano(EstadoJugador &quien_decide, EstadoJugador &otro,
                      bn::sprite_ptr &flecha, int indice_excluido_1,
                      int indice_excluido_2, FnFiltroCarta filtro,
                      bn::string_view titulo) {
  if (quien_decide.quien == OPONENTE) {
    for (int i = quien_decide.mano.size() - 1; i >= 0; --i) {
      if (i == indice_excluido_1 || i == indice_excluido_2) {
        continue;
      }
      if (filtro == nullptr ||
          filtro(obtener_info_carta(quien_decide.mano[i]))) {
        return i;
      }
    }
    return -1;
  }

  int cursor = -1;
  for (int i = 0; i < quien_decide.mano.size(); ++i) {
    if (i == indice_excluido_1 || i == indice_excluido_2) {
      continue;
    }
    if (filtro == nullptr ||
        filtro(obtener_info_carta(quien_decide.mano[i]))) {
      cursor = i;
      break;
    }
  }
  if (cursor == -1) {
    mostrar_anuncio("No hay carta valida en mano", 45);
    return -1;
  }

  espera_a_soltado();
  espera_b_soltado();

  bn::fixed_point pos_inicial = flecha.position();
  flecha.set_scale(1.25);

  bn::sprite_text_generator text_gen(fuente_compacta_sprite_font);
  text_gen.set_bg_priority(0);
  bn::vector<bn::sprite_ptr, 24> banner_sprites;
  bn::vector<bn::sprite_ptr, 16> nombre_sprites;
  text_gen.set_center_alignment();
  text_gen.generate(0, -10, titulo, banner_sprites);
  text_gen.set_left_alignment();

  auto mover_a_siguiente_disponible = [&](int dir) {
    int n = quien_decide.mano.size();
    for (int step = 1; step <= n; ++step) {
      int cand = (cursor + dir * step + n) % n;
      if (cand != indice_excluido_1 && cand != indice_excluido_2) {
        cursor = cand;
        return;
      }
    }
  };

  bool redibujar = true;
  while (true) {
    if (redibujar) {
      flecha.set_position(quien_decide.mano_sprites[cursor].position());
      nombre_sprites.clear();
      text_gen.generate(-118, 75,
                        obtener_info_carta(quien_decide.mano[cursor]).nombre,
                        nombre_sprites);
      redibujar = false;
    }

    if (bn::keypad::right_pressed()) {
      mover_a_siguiente_disponible(1);
      redibujar = true;
    } else if (bn::keypad::left_pressed()) {
      mover_a_siguiente_disponible(-1);
      redibujar = true;
    } else if (bn::keypad::l_pressed()) {
      banner_sprites.clear();
      nombre_sprites.clear();
      flecha.set_visible(false);
      ocultar_sprites_tablero(quien_decide, otro, true);
      mostrar_informacion(quien_decide.mano[cursor]);
      ocultar_sprites_tablero(quien_decide, otro, false);
      flecha.set_visible(true);
      text_gen.set_center_alignment();
      text_gen.generate(0, -10, titulo, banner_sprites);
      text_gen.set_left_alignment();
      redibujar = true;
    } else if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      const InfoCarta &info = obtener_info_carta(quien_decide.mano[cursor]);
      if (filtro == nullptr || filtro(info)) {
        flecha.set_scale(1.0);
        flecha.set_position(pos_inicial);
        return cursor;
      }
      mostrar_anuncio("Carta no valida", 35);
    } else if (bn::keypad::b_pressed()) {
      espera_b_soltado();
      flecha.set_scale(1.0);
      flecha.set_position(pos_inicial);
      return -1;
    }

    bn::core::update();
  }
}

int elegir_ataque_pokemon(const SlotPokemon &slot, IdCarta id_carta_origen,
                          bn::sprite_ptr &flecha, bool verificar_energia) {
  const InfoCarta &info = obtener_info_carta(id_carta_origen);
  if (info.num_ataques <= 0) {
    return -1;
  }

  bn::string<40> textos[2];
  const char *etiquetas[2] = {nullptr, nullptr};
  int count = info.num_ataques < 2 ? info.num_ataques : 2;
  for (int a = 0; a < count; ++a) {
    textos[a] = info.ataques[a].nombre_ataque;
    if (verificar_energia && !slot.puede_pagar_ataque(a)) {
      textos[a].append(" (X)");
    }
    etiquetas[a] = textos[a].c_str();
  }

  while (true) {
    int elegido = elegir_opcion_menu_derecha(etiquetas, count, flecha);
    if (elegido == -1) {
      return -1;
    }
    if (!verificar_energia || slot.puede_pagar_ataque(elegido)) {
      return elegido;
    }
    mostrar_anuncio("Energia insuficiente!", 40);
  }
}

int elegir_opcion_menu_derecha(const char *const *etiquetas, int num_opciones,
                               bn::sprite_ptr &flecha) {
  if (num_opciones <= 0) {
    return -1;
  }

  bn::sprite_text_generator text_menu(fuente_compacta_sprite_font);
  text_menu.set_left_alignment();
  text_menu.set_bg_priority(0);

  int max_ancho = 48;
  for (int i = 0; i < num_opciones; ++i) {
    bn::string<40> tmp = "> ";
    tmp.append(etiquetas[i]);
    int w = text_menu.width(tmp) + 12;
    if (w > max_ancho) {
      max_ancho = w;
    }
  }
  int left = 116 - max_ancho;
  if (left < -16) {
    left = -16;
  }
  int y_inicio = -(num_opciones * 12) / 2 + 4;
  int top = y_inicio - 7;
  int bottom = y_inicio + num_opciones * 12 - 2;
  if (top < -76) {
    top = -76;
  }
  if (bottom > 76) {
    bottom = 76;
  }

  bn::vector<bn::sprite_ptr, 48> menu_sprites;
  CajaFondoRect fondo(top, left, bottom, 118);

  bn::fixed_point pos_ini_flecha = flecha.position();
  flecha.set_visible(false);
  espera_a_soltado();
  espera_b_soltado();

  int opcion_cursor = 0;
  bool redibujar = true;
  int elegido = -1;

  while (!bn::keypad::b_pressed()) {
    if (redibujar) {
      menu_sprites.clear();
      for (int i = 0; i < num_opciones; ++i) {
        bn::string<40> linea = (opcion_cursor == i) ? "> " : "  ";
        linea.append(etiquetas[i]);
        if (menu_sprites.size() + 4 < menu_sprites.max_size()) {
          text_menu.generate(left + 6, y_inicio + i * 12, linea, menu_sprites);
        }
      }
      redibujar = false;
    }

    if (num_opciones > 1 && bn::keypad::down_pressed()) {
      opcion_cursor = (opcion_cursor + 1) % num_opciones;
      redibujar = true;
    } else if (num_opciones > 1 && bn::keypad::up_pressed()) {
      opcion_cursor = (opcion_cursor - 1 + num_opciones) % num_opciones;
      redibujar = true;
    } else if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      elegido = opcion_cursor;
      break;
    }

    bn::core::update();
  }

  if (elegido == -1) {
    espera_b_soltado();
  }
  flecha.set_position(pos_ini_flecha);
  flecha.set_visible(true);
  return elegido;
}

bool elegir_dos_opciones(bn::string_view pregunta, bn::string_view opciones_txt) {
  espera_a_soltado();
  espera_b_soltado();

  bn::sprite_text_generator text_gen(fuente_compacta_sprite_font);
  text_gen.set_center_alignment();
  text_gen.set_bg_priority(0);
  int w1 = text_gen.width(pregunta);
  int w2 = text_gen.width(opciones_txt);
  int ancho = (w1 > w2 ? w1 : w2) + 20;
  if (ancho < 88) {
    ancho = 88;
  } else if (ancho > 228) {
    ancho = 228;
  }
  int mitad = ancho / 2;
  int cx = POS_TABLERO[0].x().integer();
  if (cx + mitad > 118) {
    cx = 118 - mitad;
  }
  if (cx - mitad < -118) {
    cx = -118 + mitad;
  }

  bn::vector<bn::sprite_ptr, 32> sprites;
  CajaFondoRect fondo(-16, cx - mitad, 16, cx + mitad);
  text_gen.generate(cx, -8, pregunta, sprites);
  text_gen.generate(cx, 6, opciones_txt, sprites);

  while (true) {
    if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      return true;
    }
    if (bn::keypad::b_pressed()) {
      espera_b_soltado();
      return false;
    }
    bn::core::update();
  }
}

bool confirmar_accion(bn::string_view pregunta) {
  return elegir_dos_opciones(pregunta, "A: Si   B: No");
}

namespace {

// ============================================================================
// JUGAR UNA CARTA DE LA MANO DEL JUGADOR (Básicos, Evoluciones, Energías,
// Entrenadores)
// ============================================================================
bool intentar_jugar_carta_mano(EstadoJugador &j_hum, EstadoJugador &j_opo,
                               int indice_mano, bn::sprite_ptr &flecha,
                               bn::sprite_ptr &sprite_tope_deck_j,
                               IdCarta &estadio_activo,
                               bn::optional<bn::sprite_ptr> &sprite_estadio,
                               int n_turno, bn::random &random) {
  if (indice_mano < 0 || indice_mano >= j_hum.mano.size()) {
    return false;
  }

  IdCarta id = j_hum.mano[indice_mano];
  const InfoCarta &info = obtener_info_carta(id);

  bn::fixed_point pos_inicial = flecha.position();
  bn::optional<bn::sprite_ptr> boton = bn::sprite_items::boton_usar.create_sprite(
      flecha.x() + 7, flecha.y() - 7);
  flecha.set_position(flecha.x() + 8, flecha.y() - 12);
  espera_a_soltado();

  while (!bn::keypad::b_pressed()) {
    if (bn::keypad::a_pressed()) {
      espera_a_soltado();

      // 1. POKEMON BASICO -> Colocar en Activo (si está vacío) o en Banca
      if (info.es_basico()) {
        int slot_destino =
            !j_hum.campo[0].ocupado() ? 0 : j_hum.primer_slot_libre_banca();
        if (slot_destino != -1) {
          quitar_de_mano(j_hum, indice_mano);
          j_hum.campo[slot_destino].colocar_basico(
              id, pos_slot_campo(JUGADOR, slot_destino));
          flecha.set_position(POS_TABLERO[slot_destino]);
          return true;
        } else {
          mostrar_anuncio("Tu Banca esta llena!", 45);
          break;
        }
      }

      // 2. EVOLUCION (ej. Mew VMAX sobre Mew V)
      if (info.es_pokemon() && info.stage > 0) {
        if (n_turno == 0) {
          mostrar_anuncio("No puedes evolucionar en seteo", 45);
          break;
        }
        boton.reset();
        int slot_obj =
            seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_J, false);
        if (slot_obj != -1) {
          SlotPokemon &slot = j_hum.campo[slot_obj];
          if (slot.id_carta() == info.preevolucion &&
              !slot.es_recien_jugado()) {
            quitar_de_mano(j_hum, indice_mano);
            slot.evolucionar(id, pos_slot_campo(JUGADOR, slot_obj));
            mostrar_anuncio("Pokemon evolucionado!", 45);
            return true;
          } else {
            mostrar_anuncio("No puede evolucionar aun", 45);
          }
        }
        break;
      }

      // Bloquear energías y entrenadores durante el seteo inicial (n_turno ==
      // 0)
      if (n_turno == 0) {
        mostrar_anuncio("Solo Pokemon Basicos ahora", 45);
        break;
      }

      // 3. ENERGIA (BASICA o ESPECIAL)
      if (info.tipo1 == ENERGIAS_BASICA || info.tipo1 == ENERGIAS_ESPECIAL) {
        if (j_hum.energia_unida_este_turno) {
          mostrar_anuncio("Ya uniste energia este turno", 45);
          break;
        }
        boton.reset();
        int slot_obj =
            seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_J, false);
        if (slot_obj != -1) {
          if (id == ENERGIA_GOLPE_FUSION &&
              !obtener_info_carta(j_hum.campo[slot_obj].id_carta())
                   .es_golpe_fusion()) {
            mostrar_anuncio("Solo en Pokemon Golpe Fusion", 45);
            break;
          }
          quitar_de_mano(j_hum, indice_mano);
          j_hum.campo[slot_obj].agrega_mini_energia(
              info.tipo2, pos_slot_campo(JUGADOR, slot_obj));
          j_hum.energia_unida_este_turno = true;

          // Efecto del Estadio activo al unir energia (callback en InfoCarta)
          if (estadio_activo != CARTA_NINGUNA) {
            const InfoCarta &info_est = obtener_info_carta(estadio_activo);
            if (info_est.on_al_unir_energia != nullptr) {
              info_est.on_al_unir_energia(j_hum, slot_obj);
            }
          }
          return true;
        }
        break;
      }

      // 4. CARTAS DE ENTRENADOR (OBJETO, PARTIDARIO, ESTADIO - 100% GENERICO)
      if (info.tipo1 == NO_POKEMON) {
        if (info.tipo2 == PARTIDARIO) {
          if (n_turno == 1) {
            mostrar_anuncio("Turno 1: No Partidario", 45);
            break;
          }
          if (j_hum.partidario_usado_este_turno) {
            mostrar_anuncio("Solo 1 Partidario por turno", 45);
            break;
          }
        }

        // Estadio genérico
        if (info.tipo2 == ESTADIO) {
          if (estadio_activo == id) {
            mostrar_anuncio("Estadio ya esta en juego", 45);
            break;
          }
          quitar_de_mano(j_hum, indice_mano);
          if (estadio_activo != CARTA_NINGUNA && !j_hum.descarte.full()) {
            j_hum.descarte.push_back(estadio_activo);
          }
          estadio_activo = id;
          sprite_estadio = crear_sprite_carta(id, POS_TABLERO[18].x(),
                                              POS_TABLERO[18].y(), false);
          bn::string<48> msg_est = info.nombre;
          msg_est.append(" en juego!");
          mostrar_anuncio(msg_est, 45);
          return true;
        }

        // Herramienta Pokémon genérica
        if (info.es_herramienta) {
          boton.reset();
          int slot_obj =
              seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_J, false);
          if (slot_obj != -1 &&
              j_hum.campo[slot_obj].id_herramienta() == CARTA_NINGUNA) {
            quitar_de_mano(j_hum, indice_mano);
            j_hum.campo[slot_obj].unir_herramienta(id);
            bn::string<48> msg_tool = info.nombre;
            msg_tool.append(" unido!");
            mostrar_anuncio(msg_tool, 45);
            return true;
          }
          mostrar_anuncio("Ya tiene una herramienta", 45);
          break;
        }

        // Objetos y Partidarios delegados a su callback en InfoCarta
        if (info.on_jugar != nullptr) {
          ContextoCarta ctx{j_hum,   j_opo, indice_mano,
                            flecha,  boton, sprite_tope_deck_j,
                            n_turno, random};
          if (info.on_jugar(ctx)) {
            if (info.tipo2 == PARTIDARIO) {
              j_hum.partidario_usado_este_turno = true;
            }
            j_hum.descartar_energias_golpe_fusion_invalidas();
            j_opo.descartar_energias_golpe_fusion_invalidas();
            return true;
          }
          break;
        }
      }
    }
    bn::core::update();
  }

  espera_b_soltado();
  flecha.set_position(pos_inicial);
  return false;
}

// ============================================================================
// INTERACCIÓN CON UN POKÉMON EN EL CAMPO DEL JUGADOR (Atacar, Habilidad,
// Retirar)
// ============================================================================
// Devuelve true si el jugador atacó (termina su turno)
bool interactuar_slot_campo_jugador(EstadoJugador &j_hum, EstadoJugador &j_opo,
                                    int slot_idx, bn::sprite_ptr &flecha,
                                    bn::sprite_ptr &sprite_tope_deck_j,
                                    int n_turno, bn::random &random) {
  SlotPokemon &slot = j_hum.campo[slot_idx];
  if (!slot.ocupado()) {
    return false;
  }

  const InfoCarta &info = obtener_info_carta(slot.id_carta());
  bool tiene_hab_disponible =
      (info.on_habilidad_activa != nullptr && !slot.uso_habilidad());

  // En Banca solo se pueden activar habilidades (Retirar ahora vive en el Activo)
  if (slot_idx > 0 && !tiene_hab_disponible) {
    mostrar_anuncio("Sin habilidad disponible", 35);
    return false;
  }

  enum AccionMenuCampo : uint8_t {
    ACC_HABILIDAD = 0,
    ACC_ATACAR,
    ACC_RETIRAR
  };
  AccionMenuCampo opciones[3];
  const char *etiquetas[3];
  int num_opciones = 0;

  if (tiene_hab_disponible) {
    opciones[num_opciones] = ACC_HABILIDAD;
    etiquetas[num_opciones] = "Habilidad";
    ++num_opciones;
  }
  if (slot_idx == 0) {
    opciones[num_opciones] = ACC_ATACAR;
    etiquetas[num_opciones] = "Atacar";
    ++num_opciones;
    if (j_hum.cantidad_en_campo() >= 2) {
      opciones[num_opciones] = ACC_RETIRAR;
      etiquetas[num_opciones] = "Retirar";
      ++num_opciones;
    }
  }

  int opcion_cursor = elegir_opcion_menu_derecha(etiquetas, num_opciones, flecha);
  if (opcion_cursor < 0) {
    return false;
  }

  AccionMenuCampo elegida = opciones[opcion_cursor];

  // 1. Ejecutar Habilidad activa
  if (elegida == ACC_HABILIDAD) {
    bn::optional<bn::sprite_ptr> boton_dummy;
    ContextoCarta ctx{j_hum,  j_opo,       -1,
                      flecha, boton_dummy, sprite_tope_deck_j,
                      n_turno, random};
    info.on_habilidad_activa(ctx, slot_idx);
    return false;
  }

  // 2. Retirar al Pokémon Activo eligiendo un Pokémon de la Banca
  if (elegida == ACC_RETIRAR) {
    uint8_t cond_act = slot.obtener_condicion_especial();
    if (cond_act == DORMIDO || cond_act == PARALIZADO) {
      mostrar_anuncio("Estado impide retirar", 45);
      return false;
    }
    if (j_hum.retirada_usada_este_turno) {
      mostrar_anuncio("Ya retiraste este turno", 45);
      return false;
    }
    uint8_t costo_ret = info.retirada;
    if (slot.obtener_energias().size() < costo_ret) {
      mostrar_anuncio("Falta energia para retirar", 45);
      return false;
    }
    mostrar_anuncio("Elige Pokemon de Banca", 35);
    int slot_banca =
        seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_J, true);
    if (slot_banca > 0) {
      for (int c = 0; c < costo_ret; ++c) {
        IdCarta id_desc = ENERGIA_PSIQUICA;
        if (!slot.obtener_energias().empty() &&
            slot.obtener_energias().back() == GOLPE_FUSION) {
          id_desc = ENERGIA_GOLPE_FUSION;
        }
        slot.eliminar_una_energia(pos_slot_campo(JUGADOR, 0));
        if (!j_hum.descarte.full()) {
          j_hum.descarte.push_back(id_desc);
        }
      }
      intercambiar_slots_campo(j_hum, 0, slot_banca);
      j_hum.retirada_usada_este_turno = true;
      mostrar_anuncio("Pokemon Activo retirado!", 45);
    }
    return false;
  }

  // 3. Atacar con el Pokémon Activo (slot 0)
  if (n_turno == 1) {
    mostrar_anuncio("Turno 1: No se puede atacar", 45);
    return false;
  }
  uint8_t cond_atk = slot.obtener_condicion_especial();
  if (cond_atk == DORMIDO || cond_atk == PARALIZADO) {
    mostrar_anuncio("Estado impide atacar", 45);
    return false;
  }
  if (slot.bloqueado_atacar()) {
    mostrar_anuncio("Tecno Shock: No puede atacar", 45);
    return false;
  }

  int ataque_elegido =
      elegir_ataque_pokemon(slot, slot.id_carta(), flecha, true);
  if (ataque_elegido == -1) {
    return false;
  }

  if (cond_atk == CONFUNDIDO && !lanzar_moneda(random)) {
    mostrar_anuncio("Confusion: -30 PS!", 45);
    slot.recibir_danho(30);
    if (slot.obtener_ps_restantes() <= 0) {
      debilitar_slot(j_hum, 0, j_opo, &flecha);
    }
    return true;
  }

  return ejecutar_ataque(j_hum, j_opo, ataque_elegido, flecha, random);
}

// ============================================================================
// INTELIGENCIA ARTIFICIAL DEL OPONENTE (Utility / Rule-Based AI)
// ============================================================================
void turno_oponente(EstadoJugador &j_opo, EstadoJugador &j_hum,
                    bn::sprite_ptr &carta_o, IdCarta &estadio_activo,
                    bn::optional<bn::sprite_ptr> &sprite_estadio, int n_turno,
                    bn::random &random) {
  j_opo.iniciar_nuevo_turno();
  BN_LOG("=== TURNO BOT #", n_turno, " (mano=", j_opo.mano.size(),
         ", deck=", j_opo.deck.size(), ") ===");
  mostrar_anuncio("Turno del Rival", 50);

  robar_cartas(j_opo, carta_o, 1);
  BN_LOG("[BOT] Roba carta -> mano=", j_opo.mano.size(),
         ", deck=", j_opo.deck.size());
  wait_frames(DELAY_ACCION_BOT_FRAMES);

  bn::sprite_ptr flecha_ia =
      bn::sprite_items::flecha.create_sprite(POS_TABLERO[6]);
  flecha_ia.set_visible(false);

  bn::vector<bn::sprite_ptr, 4> preview_bot;
  IdCarta preview_bot_id = CARTA_NINGUNA;
  auto mostrar_preview_bot = [&preview_bot, &preview_bot_id](IdCarta id) {
    preview_bot.clear();
    preview_bot_id = id;
    if (id != CARTA_NINGUNA) {
      preview_bot = dibuja_carta_full(id, -87, -103);
    }
    bn::core::update();
  };

  // 1. Bajar Pokémon Básicos de la mano a la Banca
  for (int i = j_opo.mano.size() - 1; i >= 0; --i) {
    if (obtener_info_carta(j_opo.mano[i]).es_basico()) {
      int slot_b =
          !j_opo.campo[0].ocupado() ? 0 : j_opo.primer_slot_libre_banca();
      if (slot_b != -1) {
        IdCarta b_id = quitar_de_mano(j_opo, i);
        j_opo.campo[slot_b].colocar_basico(b_id,
                                           pos_slot_campo(OPONENTE, slot_b));
        mostrar_preview_bot(b_id);
        BN_LOG("[BOT] Baja Basico ", obtener_info_carta(b_id).nombre,
               " en slot ", slot_b);
        wait_frames(DELAY_ACCION_BOT_FRAMES);
      }
    }
  }

  // 2. Evolucionar Pokémon en mesa si tiene la evolución en mano
  for (int i = j_opo.mano.size() - 1; i >= 0; --i) {
    const InfoCarta &info_m = obtener_info_carta(j_opo.mano[i]);
    if (info_m.es_pokemon() && info_m.stage > 0) {
      for (int s = 0; s < 6; ++s) {
        if (j_opo.campo[s].ocupado() &&
            j_opo.campo[s].id_carta() == info_m.preevolucion &&
            !j_opo.campo[s].es_recien_jugado()) {
          IdCarta evo_id = quitar_de_mano(j_opo, i);
          j_opo.campo[s].evolucionar(evo_id, pos_slot_campo(OPONENTE, s));
          mostrar_preview_bot(evo_id);
          BN_LOG("[BOT] Evoluciona slot ", s, " a ", info_m.nombre);
          bn::string<48> msg_evo = "Rival evoluciono a ";
          msg_evo.append(info_m.nombre);
          mostrar_anuncio(msg_evo, 50);
          wait_frames(DELAY_ACCION_BOT_FRAMES);
          break;
        }
      }
    }
  }

  // 3. Jugar Entrenadores (Estadios, Herramientas, Objetos y Partidarios)
  for (int i = j_opo.mano.size() - 1; i >= 0; --i) {
    if (i >= j_opo.mano.size()) {
      continue;
    }
    IdCarta id_m = j_opo.mano[i];
    const InfoCarta &info_m = obtener_info_carta(id_m);
    if (info_m.tipo1 != NO_POKEMON) {
      continue;
    }

    if (info_m.tipo2 == ESTADIO) {
      if (estadio_activo != id_m) {
        quitar_de_mano(j_opo, i);
        if (estadio_activo != CARTA_NINGUNA && !j_opo.descarte.full()) {
          j_opo.descarte.push_back(estadio_activo);
        }
        estadio_activo = id_m;
        sprite_estadio = crear_sprite_carta(id_m, POS_TABLERO[18].x(),
                                            POS_TABLERO[18].y(), false);
        mostrar_preview_bot(id_m);
        BN_LOG("[BOT] Juega Estadio ", info_m.nombre);
        bn::string<48> msg_est = "Rival jugo ";
        msg_est.append(info_m.nombre);
        mostrar_anuncio(msg_est, 45);
        wait_frames(DELAY_ACCION_BOT_FRAMES);
      }
      continue;
    }

    if (info_m.es_herramienta) {
      if (j_opo.campo[0].ocupado() &&
          j_opo.campo[0].id_herramienta() == CARTA_NINGUNA) {
        quitar_de_mano(j_opo, i);
        j_opo.campo[0].unir_herramienta(id_m);
        mostrar_preview_bot(id_m);
        BN_LOG("[BOT] Une Herramienta ", info_m.nombre, " al Activo");
        bn::string<48> msg_tool = "Rival unio ";
        msg_tool.append(info_m.nombre);
        mostrar_anuncio(msg_tool, 45);
        wait_frames(DELAY_ACCION_BOT_FRAMES);
      }
      continue;
    }

    if (info_m.tipo2 == PARTIDARIO &&
        (n_turno == 1 || j_opo.partidario_usado_este_turno)) {
      continue;
    }

    if (info_m.on_jugar != nullptr) {
      BN_LOG("[BOT] Intenta jugar ", info_m.nombre, " (idx=", i, ")");
      IdCarta prev_id = preview_bot_id;
      mostrar_preview_bot(id_m);
      bn::optional<bn::sprite_ptr> boton_dummy;
      ContextoCarta ctx{j_opo,       j_hum,   i,       flecha_ia,
                        boton_dummy, carta_o, n_turno, random};
      if (info_m.on_jugar(ctx)) {
        if (info_m.tipo2 == PARTIDARIO) {
          j_opo.partidario_usado_este_turno = true;
        }
        j_opo.descartar_energias_golpe_fusion_invalidas();
        j_hum.descartar_energias_golpe_fusion_invalidas();
        BN_LOG("[BOT] Jugo ", info_m.nombre, " OK -> mano=", j_opo.mano.size());
        // Si la carta modifico la mano (ej. Ultra Ball), ajustamos el indice
        if (i >= j_opo.mano.size()) {
          i = j_opo.mano.size();
        }
        wait_frames(DELAY_ACCION_BOT_FRAMES);
      } else {
        mostrar_preview_bot(prev_id);
        BN_LOG("[BOT] No pudo jugar ", info_m.nombre);
      }
    }
  }

  // 4. Unir Energía Básica (prioriza al Activo si le falta energía para atacar,
  // si no a banca)
  for (int i = 0; i < j_opo.mano.size(); ++i) {
    IdCarta id_e = j_opo.mano[i];
    const InfoCarta &info_m = obtener_info_carta(id_e);
    if ((info_m.tipo1 == ENERGIAS_BASICA ||
         info_m.tipo1 == ENERGIAS_ESPECIAL) &&
        !j_opo.energia_unida_este_turno) {
      bool solo_gf = (id_e == ENERGIA_GOLPE_FUSION);
      int slot_destino = -1;
      auto es_valido = [&](int s) {
        return j_opo.campo[s].ocupado() &&
               (!solo_gf ||
                obtener_info_carta(j_opo.campo[s].id_carta()).es_golpe_fusion());
      };
      if (es_valido(0) && j_opo.campo[0].obtener_energias().size() < 2) {
        slot_destino = 0;
      } else {
        for (int s = 1; s < 6; ++s) {
          if (es_valido(s) && j_opo.campo[s].obtener_energias().size() < 2) {
            slot_destino = s;
            break;
          }
        }
        if (slot_destino == -1 && es_valido(0)) {
          slot_destino = 0;
        } else if (slot_destino == -1) {
          for (int s = 1; s < 6; ++s) {
            if (es_valido(s)) {
              slot_destino = s;
              break;
            }
          }
        }
      }
      if (slot_destino == -1) {
        continue;
      }
      quitar_de_mano(j_opo, i);
      j_opo.unir_energia_a_slot(slot_destino, info_m.tipo2);
      j_opo.energia_unida_este_turno = true;
      mostrar_preview_bot(id_e);
      BN_LOG("[BOT] Une Energia a slot ", slot_destino);
      if (estadio_activo != CARTA_NINGUNA) {
        const InfoCarta &info_est = obtener_info_carta(estadio_activo);
        if (info_est.on_al_unir_energia != nullptr) {
          info_est.on_al_unir_energia(j_opo, slot_destino);
        }
      }
      mostrar_anuncio("Rival unio Energia", 40);
      wait_frames(DELAY_ACCION_BOT_FRAMES);
      break;
    }
  }

  // 5. Activar habilidades activas en campo
  for (int s = 0; s < 6; ++s) {
    if (!j_opo.campo[s].ocupado() || j_opo.campo[s].uso_habilidad()) {
      continue;
    }
    IdCarta id_s = j_opo.campo[s].id_carta();
    const InfoCarta &info_s = obtener_info_carta(id_s);
    if (info_s.on_habilidad_activa != nullptr) {
      BN_LOG("[BOT] Usa habilidad de ", info_s.nombre, " (slot=", s, ")");
      IdCarta prev_id = preview_bot_id;
      mostrar_preview_bot(id_s);
      bn::optional<bn::sprite_ptr> boton_dummy;
      ContextoCarta ctx{j_opo,       j_hum,   -1,      flecha_ia,
                        boton_dummy, carta_o, n_turno, random};
      if (info_s.on_habilidad_activa(ctx, s)) {
        wait_frames(DELAY_ACCION_BOT_FRAMES);
      } else {
        mostrar_preview_bot(prev_id);
      }
    }
  }

  // 6. Fase de Ataque de la IA
  SlotPokemon &activo_ia = j_opo.campo[0];
  uint8_t cond_ia = activo_ia.obtener_condicion_especial();
  if (n_turno > 1 && activo_ia.ocupado() && !activo_ia.bloqueado_atacar() &&
      cond_ia != DORMIDO && cond_ia != PARALIZADO) {
    const InfoCarta &info_act = obtener_info_carta(activo_ia.id_carta());
    int mejor_ataque = -1;
    for (int a = info_act.num_ataques - 1; a >= 0; --a) {
      if (activo_ia.puede_pagar_ataque(a)) {
        mejor_ataque = a;
        break;
      }
    }
    if (mejor_ataque != -1) {
      mostrar_preview_bot(activo_ia.id_carta());
      BN_LOG("[BOT] Ataca con ", info_act.nombre, " (ataque=", mejor_ataque, ")");
      wait_frames(DELAY_ACCION_BOT_FRAMES);
      if (cond_ia == CONFUNDIDO && !lanzar_moneda(random)) {
        mostrar_anuncio("Confusion rival: -30 PS!", 45);
        activo_ia.recibir_danho(30);
        if (activo_ia.obtener_ps_restantes() <= 0) {
          debilitar_slot(j_opo, 0, j_hum, nullptr);
        }
      } else {
        ejecutar_ataque(j_opo, j_hum, mejor_ataque, flecha_ia, random);
      }
    } else {
      BN_LOG("[BOT] Termina turno sin atacar (energia insuficiente)");
      mostrar_anuncio("Rival termina su turno", 40);
    }
  } else {
    BN_LOG("[BOT] Termina turno sin atacar");
    mostrar_anuncio("Rival termina su turno", 40);
  }
  j_hum.refrescar_sprite_descarte();
  j_opo.refrescar_sprite_descarte();
  BN_LOG("=== FIN TURNO BOT #", n_turno, " ===");
}

// ============================================================================
// SETEO INICIAL
// ============================================================================
void seteo_inicial(EstadoJugador &j_hum, EstadoJugador &j_opo,
                   bn::random &random) {
  // 1. La IA busca su primer Pokémon Básico en mano
  int idx_basico_ia = 0;
  for (int i = 0; i < j_opo.mano.size(); ++i) {
    if (obtener_info_carta(j_opo.mano[i]).es_basico()) {
      idx_basico_ia = i;
      break;
    }
  }
  IdCarta activo_ia = quitar_de_mano(j_opo, idx_basico_ia);
  j_opo.campo[0].colocar_basico(activo_ia, pos_slot_campo(OPONENTE, 0));

  // 2. El jugador coloca sus Pokémon Básicos
  bn::vector<bn::sprite_ptr, 12> anuncio;
  bn::sprite_text_generator text(fuente_compacta_sprite_font);
  text.set_center_alignment();
  text.set_bg_priority(0);
  constexpr const char *MSG_SETEO = "Coloca tus Pokémon Básicos";
  int mitad_anuncio = (text.width(MSG_SETEO) + 16) / 2;
  int cx_anuncio = POS_TABLERO[0].x().integer();
  if (cx_anuncio + mitad_anuncio > 118) {
    cx_anuncio = 118 - mitad_anuncio;
  }
  bn::optional<CajaFondoRect> fondo_anuncio;
  fondo_anuncio.emplace(-10, cx_anuncio - mitad_anuncio, 10,
                        cx_anuncio + mitad_anuncio);
  text.generate(cx_anuncio, 0, MSG_SETEO, anuncio);

  VistaPreviaLateral vista_previa;

  bn::sprite_ptr flecha = bn::sprite_items::flecha.create_sprite(
      !j_hum.mano_sprites.empty() ? j_hum.mano_sprites[0].position()
                                  : POS_TABLERO[0]);
  flecha.set_bg_priority(2);

  IdCarta estadio_dummy = CARTA_NINGUNA;
  bn::optional<bn::sprite_ptr> sprite_estadio_dummy;
  bn::sprite_ptr dummy_deck =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[12]);
  dummy_deck.set_visible(false);

  bool actualizado = true;
  InfoSeleccionCursor cursor_info;

  while (true) {
    if (bn::keypad::up_pressed()) {
      flecha.set_position(mas_cercano(flecha.position(), j_hum, j_opo, ARRIBA));
      actualizado = true;
    } else if (bn::keypad::down_pressed()) {
      flecha.set_position(mas_cercano(flecha.position(), j_hum, j_opo, ABAJO));
      actualizado = true;
    } else if (bn::keypad::right_pressed()) {
      flecha.set_position(
          mas_cercano(flecha.position(), j_hum, j_opo, DERECHA));
      actualizado = true;
    } else if (bn::keypad::left_pressed()) {
      flecha.set_position(
          mas_cercano(flecha.position(), j_hum, j_opo, IZQUIERDA));
      actualizado = true;
    }

    if (actualizado) {
      cursor_info = obtener_carta_bajo_flecha(flecha.position(), j_hum, j_opo,
                                              estadio_dummy);
      vista_previa.actualizar(cursor_info, j_hum, j_opo);
      actualizado = false;
    }

    // Botón L: Ver información detallada de la carta (solo si hay una carta
    // válida visible)
    if (bn::keypad::l_pressed() && cursor_info.carta != CARTA_NINGUNA) {
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(false);
      }
      fondo_anuncio.reset();
      vista_previa.limpiar();
      flecha.set_visible(false);
      ocultar_sprites_tablero(j_hum, j_opo, true);

      mostrar_informacion(cursor_info.carta);

      ocultar_sprites_tablero(j_hum, j_opo, false);
      flecha.set_visible(true);
      fondo_anuncio.emplace(-10, cx_anuncio - mitad_anuncio, 10,
                            cx_anuncio + mitad_anuncio);
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(true);
      }
      actualizado = true;
    }

    // Botón A en la mano: colocar básico
    if (bn::keypad::a_pressed() && cursor_info.indice_mano_j != -1) {
      vista_previa.limpiar();
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(false);
      }
      fondo_anuncio.reset();
      if (intentar_jugar_carta_mano(j_hum, j_opo, cursor_info.indice_mano_j,
                                    flecha, dummy_deck, estadio_dummy,
                                    sprite_estadio_dummy, 0, random)) {
        flecha.set_position(reubicar_flecha_a_carta_cercana(
            flecha.position(), j_hum, j_opo, estadio_dummy));
      }
      fondo_anuncio.emplace(-10, cx_anuncio - mitad_anuncio, 10,
                            cx_anuncio + mitad_anuncio);
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(true);
      }
      actualizado = true;
    }

    // Botón B cuando ya hay un Pokémon Activo: confirmar "Listo"
    if (bn::keypad::b_pressed() && j_hum.campo[0].ocupado()) {
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(false);
      }
      fondo_anuncio.reset();
      const char *opciones[] = {"Listo"};
      if (elegir_opcion_menu_derecha(opciones, 1, flecha) == 0) {
        return;
      }
      fondo_anuncio.emplace(-10, cx_anuncio - mitad_anuncio, 10,
                            cx_anuncio + mitad_anuncio);
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(true);
      }
    }

    random.update();
    bn::core::update();
  }
}

// ============================================================================
// TURNO DEL JUGADOR
// ============================================================================
void turno_jugador(EstadoJugador &j_hum, EstadoJugador &j_opo,
                   bn::sprite_ptr &carta_j, IdCarta &estadio_activo,
                   bn::optional<bn::sprite_ptr> &sprite_estadio, int n_turno,
                   bn::random &random) {
  j_hum.iniciar_nuevo_turno();
  mostrar_anuncio("Tu turno", 45);

  robar_cartas(j_hum, carta_j, 1);

  bn::sprite_ptr flecha =
      bn::sprite_items::flecha.create_sprite(POS_TABLERO[0]);
  flecha.set_bg_priority(2);

  VistaPreviaLateral vista_previa;

  bool actualizado = true;
  InfoSeleccionCursor cursor_info;

  while (true) {
    if (bn::keypad::up_pressed()) {
      flecha.set_position(mas_cercano(flecha.position(), j_hum, j_opo, ARRIBA));
      actualizado = true;
    } else if (bn::keypad::down_pressed()) {
      flecha.set_position(mas_cercano(flecha.position(), j_hum, j_opo, ABAJO));
      actualizado = true;
    } else if (bn::keypad::right_pressed()) {
      flecha.set_position(
          mas_cercano(flecha.position(), j_hum, j_opo, DERECHA));
      actualizado = true;
    } else if (bn::keypad::left_pressed()) {
      flecha.set_position(
          mas_cercano(flecha.position(), j_hum, j_opo, IZQUIERDA));
      actualizado = true;
    }

    if (actualizado) {
      cursor_info = obtener_carta_bajo_flecha(flecha.position(), j_hum, j_opo,
                                              estadio_activo);
      vista_previa.actualizar(cursor_info, j_hum, j_opo);
      actualizado = false;
    }

    // Botón L: Mostrar información de la carta seleccionada
    if (bn::keypad::l_pressed() && cursor_info.carta != CARTA_NINGUNA) {
      vista_previa.limpiar();
      flecha.set_visible(false);
      ocultar_sprites_tablero(j_hum, j_opo, true);

      mostrar_informacion(cursor_info.carta);

      ocultar_sprites_tablero(j_hum, j_opo, false);
      flecha.set_visible(true);
      actualizado = true;
    }

    // Botón B: Terminar turno sin atacar
    if (bn::keypad::b_pressed()) {
      const char *opciones[] = {"Listo"};
      if (elegir_opcion_menu_derecha(opciones, 1, flecha) == 0) {
        return;
      }
    }

    // Botón A: Jugar carta de la mano, usar Pokémon en campo o consultar
    // contadores de zonas
    if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      if (cursor_info.indice_mano_j != -1) {
        vista_previa.limpiar();
        if (intentar_jugar_carta_mano(j_hum, j_opo, cursor_info.indice_mano_j,
                                      flecha, carta_j, estadio_activo,
                                      sprite_estadio, n_turno, random)) {
          flecha.set_position(reubicar_flecha_a_carta_cercana(
              flecha.position(), j_hum, j_opo, estadio_activo));
        }
        j_hum.refrescar_sprite_descarte();
        j_opo.refrescar_sprite_descarte();
        actualizado = true;
      } else if (cursor_info.slot_campo_j != -1) {
        vista_previa.limpiar();
        bool termino_turno = interactuar_slot_campo_jugador(
            j_hum, j_opo, cursor_info.slot_campo_j, flecha, carta_j, n_turno,
            random);
        j_hum.refrescar_sprite_descarte();
        j_opo.refrescar_sprite_descarte();
        if (termino_turno) {
          return;
        }
        flecha.set_position(reubicar_flecha_a_carta_cercana(
            flecha.position(), j_hum, j_opo, estadio_activo));
        actualizado = true;
      } else if (flecha.position() == POS_TABLERO[14] ||
                 flecha.position() == POS_TABLERO[15]) {
        const char *opciones[] = {"Inspeccionar"};
        if (elegir_opcion_menu_derecha(opciones, 1, flecha) == 0) {
          vista_previa.limpiar();
          if (flecha.position() == POS_TABLERO[14]) {
            explorar_lista_cartas(j_hum.descarte, j_hum, j_opo, flecha,
                                  "Tu Descarte");
          } else {
            explorar_lista_cartas(j_opo.descarte, j_hum, j_opo, flecha,
                                  "Descarte Rival");
          }
          actualizado = true;
        }
      } else {
        int informacion = -1;
        if (flecha.position() == POS_TABLERO[12]) {
          informacion = j_hum.deck.size();
        } else if (flecha.position() == POS_TABLERO[13]) {
          informacion = j_opo.deck.size();
        } else if (flecha.position() == POS_TABLERO[16]) {
          informacion = j_hum.premios.size();
        } else if (flecha.position() == POS_TABLERO[17]) {
          informacion = j_opo.premios.size();
        }

        if (informacion != -1) {
          bn::vector<bn::sprite_ptr, 4> texto_informacion;
          bn::sprite_text_generator text_i(fuente_compacta_sprite_font);
          text_i.set_bg_priority(0);
          text_i.generate(flecha.x() - 8, flecha.y() - 6,
                          bn::to_string<16>(informacion), texto_informacion);

          while (!bn::keypad::b_pressed() && !bn::keypad::a_pressed()) {
            bn::core::update();
          }
          espera_b_soltado();
          espera_a_soltado();
        }
      }
    }

    random.update();
    bn::core::update();
  }
}

} // namespace

// ============================================================================
// MÉTODOS DE EstadoJugador
// ============================================================================
int EstadoJugador::cantidad_en_campo() const {
  int count = 0;
  for (const SlotPokemon &s : campo) {
    if (s.ocupado()) {
      ++count;
    }
  }
  return count;
}

int EstadoJugador::primer_slot_libre_banca() const {
  for (int i = 1; i < 6; ++i) {
    if (!campo[i].ocupado()) {
      return i;
    }
  }
  return -1;
}

int EstadoJugador::contar_golpe_fusion_en_campo() const {
  int count = 0;
  for (const SlotPokemon &s : campo) {
    if (s.ocupado() && obtener_info_carta(s.id_carta()).es_golpe_fusion()) {
      ++count;
    }
  }
  return count;
}

int EstadoJugador::contar_energias_en_campo() const {
  int count = 0;
  for (const SlotPokemon &s : campo) {
    if (s.ocupado()) {
      count += s.obtener_energias().size();
    }
  }
  return count;
}

int EstadoJugador::contar_energias_golpe_fusion_en_campo() const {
  int count = 0;
  for (const SlotPokemon &s : campo) {
    if (s.ocupado()) {
      count += s.contar_energias_golpe_fusion();
    }
  }
  return count;
}

void EstadoJugador::descartar_energias_golpe_fusion_invalidas() {
  for (int i = 0; i < 6; ++i) {
    if (campo[i].ocupado() &&
        !obtener_info_carta(campo[i].id_carta()).es_golpe_fusion()) {
      while (campo[i].tiene_energia_golpe_fusion()) {
        campo[i].eliminar_energia(GOLPE_FUSION, pos_slot_campo(quien, i));
        if (!descarte.full()) {
          descarte.push_back(ENERGIA_GOLPE_FUSION);
        }
      }
    }
  }
}

void EstadoJugador::refrescar_sprite_descarte() {
  if (descarte.empty()) {
    sprite_descarte.reset();
    return;
  }
  bn::fixed_point pos = POS_TABLERO[(quien == JUGADOR) ? 14 : 15];
  sprite_descarte = crear_sprite_carta(descarte.back(), pos.x(), pos.y(), false);
}

void EstadoJugador::unir_energia_a_slot(int slot, uint8_t tipo_energia) {
  if (slot >= 0 && slot < 6 && campo[slot].ocupado()) {
    campo[slot].agrega_mini_energia(tipo_energia, pos_slot_campo(quien, slot));
  }
}

void EstadoJugador::iniciar_nuevo_turno() {
  energia_unida_este_turno = false;
  partidario_usado_este_turno = false;
  retirada_usada_este_turno = false;
  caramelos_energeticos_turno = 0;
  for (SlotPokemon &s : campo) {
    if (s.ocupado()) {
      s.marcar_nuevo_turno();
    }
  }
}

void barajear_mazo(bn::vector<IdCarta, 60> &deck, bn::random &random) {
  int n = deck.size();
  if (n <= 1) {
    return;
  }
  for (int i = n - 1; i > 0; --i) {
    int j = random.get_int(0, i + 1);
    if (j > i) {
      j = i;
    }
    IdCarta temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

void chequeo_pokemon_entre_turnos(EstadoJugador &quien_termino,
                                  EstadoJugador &otro, bn::random &random) {
  // La Parálisis se cura al terminar el turno del jugador afectado
  if (quien_termino.campo[0].ocupado() &&
      quien_termino.campo[0].obtener_condicion_especial() == PARALIZADO) {
    quien_termino.campo[0].establecer_condicion_especial(NINGUNO);
  }

  EstadoJugador *par[2] = {&quien_termino, &otro};
  for (int i = 0; i < 2; ++i) {
    EstadoJugador &jug = *par[i];
    EstadoJugador &riv = *par[1 - i];
    SlotPokemon &act = jug.campo[0];
    if (!act.ocupado()) {
      continue;
    }
    uint8_t cond = act.obtener_condicion_especial();
    if (cond == ENVENENADO) {
      mostrar_anuncio("Veneno: -10 PS", 35);
      act.recibir_danho(10);
    } else if (cond == QUEMADO) {
      mostrar_anuncio("Quemadura: -20 PS", 35);
      act.recibir_danho(20);
      if (act.obtener_ps_restantes() > 0 && lanzar_moneda(random)) {
        act.establecer_condicion_especial(NINGUNO);
        mostrar_anuncio("Quemadura curada!", 35);
      }
    } else if (cond == DORMIDO) {
      if (lanzar_moneda(random)) {
        act.establecer_condicion_especial(NINGUNO);
        mostrar_anuncio("Pokemon desperto!", 35);
      }
    }
    if (act.obtener_ps_restantes() <= 0) {
      debilitar_slot(jug, 0, riv, nullptr);
      jug.refrescar_sprite_descarte();
    }
  }
}

// ============================================================================
// FUNCIÓN PRINCIPAL DE COMBATE
// ============================================================================
bool combate(const bn::vector<IdCarta, 60> &mazo_inicial_j,
             const bn::vector<IdCarta, 60> &mazo_inicial_o,
             bn::random &random) {
  bn::regular_bg_ptr fondo = bn::regular_bg_items::playmat.create_bg(0, 0);

  EstadoJugador jugador;
  jugador.quien = JUGADOR;
  jugador.deck = mazo_inicial_j;

  EstadoJugador oponente;
  oponente.quien = OPONENTE;
  oponente.deck = mazo_inicial_o;

  // Moneda inicial: el jugador elige Cara o Sello antes de lanzar
  bool eligio_cara = elegir_dos_opciones("Elige moneda", "A: Cara   B: Sello");
  bool salio_cara = lanzar_moneda(random);
  bool jugador_va_primero = false;
  if (salio_cara == eligio_cara) {
    jugador_va_primero = confirmar_accion("Ganaste! Ir primero?");
  } else {
    mostrar_anuncio("Rival gano y va 1ro", 50);
    jugador_va_primero = false;
  }

  // Decks
  bn::sprite_ptr jugador_inferior =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[12]);
  bn::sprite_ptr jugador_superior =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[12]);

  bn::sprite_ptr oponente_inferior =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[13]);
  bn::sprite_ptr oponente_superior =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[13]);

  // Barajeo y mano inicial del jugador (con Mulligan)
  int mulligans_j = 0;
  barajear_mazo(jugador.deck, random);
  robar_cartas(jugador, jugador_superior, 7);
  while (!mano_tiene_basico(jugador)) {
    ++mulligans_j;
    mostrar_anuncio("No tienes Pokemon basicos", 55);
    while (!jugador.mano.empty()) {
      jugador.deck.push_back(jugador.mano.back());
      jugador.mano.pop_back();
    }
    jugador.mano_sprites.clear();
    barajear_mazo(jugador.deck, random);
    robar_cartas(jugador, jugador_superior, 7);
  }

  // Barajeo y mano inicial del oponente (con Mulligan)
  int mulligans_o = 0;
  barajear_mazo(oponente.deck, random);
  robar_cartas(oponente, oponente_superior, 7);
  while (!mano_tiene_basico(oponente)) {
    ++mulligans_o;
    mostrar_anuncio("Rival no tiene basicos", 55);
    while (!oponente.mano.empty()) {
      oponente.deck.push_back(oponente.mano.back());
      oponente.mano.pop_back();
    }
    oponente.mano_sprites.clear();
    barajear_mazo(oponente.deck, random);
    robar_cartas(oponente, oponente_superior, 7);
  }

  // Cartas extra por diferencia neta de Mulligans (regla oficial)
  if (mulligans_o > mulligans_j) {
    int extra = mulligans_o - mulligans_j;
    bn::string<32> preg = "Robar ";
    preg.append(bn::to_string<4>(extra));
    preg.append(extra == 1 ? " carta (Mulligan)?" : " cartas (Mulligan)?");
    if (confirmar_accion(preg)) {
      robar_cartas(jugador, jugador_superior, extra);
    }
  } else if (mulligans_j > mulligans_o) {
    int extra = mulligans_j - mulligans_o;
    mostrar_anuncio("Rival roba por Mulligan", 45);
    robar_cartas(oponente, oponente_superior, extra);
  }

  // Colocar 6 premios para cada jugador
  for (int i = 0; i < 6; ++i) {
    jugador.premios.push_back(jugador.deck.back());
    jugador.deck.pop_back();
  }
  bn::sprite_ptr jugador_premios =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[16]);

  for (int i = 0; i < 6; ++i) {
    oponente.premios.push_back(oponente.deck.back());
    oponente.deck.pop_back();
  }
  bn::sprite_ptr oponente_premios =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[17]);

  // Fase de Seteo Inicial
  seteo_inicial(jugador, oponente, random);

  IdCarta estadio_activo = CARTA_NINGUNA;
  bn::optional<bn::sprite_ptr> sprite_estadio;
  int n_turno = 1;
  bool turno_es_jugador = jugador_va_primero;

  // Bucle principal de turnos
  while (true) {
    if (turno_es_jugador) {
      if (jugador.deck.empty()) {
        mostrar_anuncio("Sin cartas en mazo: Derrota!", 120);
        return false;
      }
      turno_jugador(jugador, oponente, jugador_superior, estadio_activo,
                    sprite_estadio, n_turno, random);

      if (jugador.premios.empty() || !oponente.campo[0].ocupado()) {
        mostrar_anuncio("VICTORIA! Ganaste el duelo!", 150);
        return true;
      }
      chequeo_pokemon_entre_turnos(jugador, oponente, random);
      if (jugador.premios.empty() || !oponente.campo[0].ocupado()) {
        mostrar_anuncio("VICTORIA! Ganaste el duelo!", 150);
        return true;
      }
      if (oponente.premios.empty() || !jugador.campo[0].ocupado()) {
        mostrar_anuncio("DERROTA! El rival gano", 150);
        return false;
      }
    } else {
      if (oponente.deck.empty()) {
        mostrar_anuncio("Rival sin mazo: VICTORIA!", 150);
        return true;
      }
      turno_oponente(oponente, jugador, oponente_superior, estadio_activo,
                     sprite_estadio, n_turno, random);

      if (oponente.premios.empty() || !jugador.campo[0].ocupado()) {
        mostrar_anuncio("DERROTA! El rival gano", 150);
        return false;
      }
      chequeo_pokemon_entre_turnos(oponente, jugador, random);
      if (jugador.premios.empty() || !oponente.campo[0].ocupado()) {
        mostrar_anuncio("VICTORIA! Ganaste el duelo!", 150);
        return true;
      }
      if (oponente.premios.empty() || !jugador.campo[0].ocupado()) {
        mostrar_anuncio("DERROTA! El rival gano", 150);
        return false;
      }
    }

    turno_es_jugador = !turno_es_jugador;
    ++n_turno;
    bn::core::update();
  }
}
