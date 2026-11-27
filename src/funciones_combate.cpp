#include "funciones_combate.h"
#include "base_datos_cartas.h"
#include "funciones_cartas.h"
#include "funciones_mostrar_informacion.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_math.h"
#include "bn_regular_bg_items_playmat.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_items_boton_listo.h"
#include "bn_sprite_items_boton_usar.h"
#include "bn_sprite_items_carta_back.h"
#include "bn_sprite_items_flecha.h"
#include "bn_sprite_palette_items_p_flecha_alt.h"
#include "bn_sprite_palette_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_string.h"
#include "common_variable_8x8_sprite_font.h"

namespace {

// Posiciones fijas del tablero
constexpr bn::fixed_point POS_TABLERO[19] = {
    // Jugador: [0] Activo, [1..5] Banca 1..5
    bn::fixed_point(24, 10), bn::fixed_point(-26, 36), bn::fixed_point(-1, 36),
    bn::fixed_point(24, 36), bn::fixed_point(49, 36), bn::fixed_point(74, 36),

    // Oponente: [6] Activo, [7..11] Banca 1..5
    bn::fixed_point(24, -17), bn::fixed_point(-26, -41),
    bn::fixed_point(-1, -41), bn::fixed_point(24, -41),
    bn::fixed_point(49, -41), bn::fixed_point(74, -41),

    // Decks [12, 13]
    bn::fixed_point(97, 11), bn::fixed_point(-47, -18),

    // Descartes [14, 15]
    bn::fixed_point(97, 37), bn::fixed_point(-47, -40),

    // Premios [16, 17]
    bn::fixed_point(-47, 13), bn::fixed_point(97, -19),

    // Estadio [18]
    bn::fixed_point(-26, -3)};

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

void mostrar_anuncio(bn::string_view mensaje, int frames = 55) {
  bn::vector<bn::sprite_ptr, 16> sprites;
  bn::sprite_text_generator text(common::variable_8x8_sprite_font);
  text.set_center_alignment();
  text.set_bg_priority(0);
  text.generate(0, 0, mensaje, sprites);
  wait_frames(frames);
}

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
  int pos_inicial = -separacion * (n - 1) / 2;
  int y = (jug.quien == JUGADOR) ? 62 : -68;

  for (int i = 0; i < n; ++i) {
    jug.mano_sprites[i].set_position(pos_inicial + separacion * i, y);
  }
}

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

bool mano_tiene_basico(const EstadoJugador &jug) {
  for (IdCarta id : jug.mano) {
    if (obtener_info_carta(id).es_basico()) {
      return true;
    }
  }
  return false;
}

// Oculta o muestra los sprites del tablero cuando se abre el visor L para no
// superar los 128 sprites OAM
void ocultar_sprites_tablero(EstadoJugador &j1, EstadoJugador &j2,
                             bool ocultar) {
  for (bn::sprite_ptr &s : j1.mano_sprites) {
    s.set_visible(!ocultar);
  }
  for (bn::sprite_ptr &s : j2.mano_sprites) {
    s.set_visible(!ocultar);
  }
  for (SlotPokemon &slot : j1.campo) {
    slot.ocultar_sprites(ocultar);
  }
  for (SlotPokemon &slot : j2.campo) {
    slot.ocultar_sprites(ocultar);
  }
}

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

// Cuando el Activo cae debilitado, manda sus cartas al descarte y promueve el
// primer Pokemon de banca
void debilitar_slot(EstadoJugador &defensor, int slot_idx,
                    EstadoJugador &atacante) {
  SlotPokemon &slot = defensor.campo[slot_idx];
  if (!slot.ocupado()) {
    return;
  }
  IdCarta id_caido = slot.id_carta();
  const InfoCarta &info = obtener_info_carta(id_caido);
  int premios_a_tomar = info.premios_al_caer > 0 ? info.premios_al_caer : 1;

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
    if (tipo_e == PSIQUICO && !defensor.descarte.full()) {
      defensor.descarte.push_back(ENERGIA_PSIQUICA);
    }
  }
  slot.limpiar();

  // El atacante toma sus premios
  for (int p = 0; p < premios_a_tomar && !atacante.premios.empty(); ++p) {
    IdCarta premio = atacante.premios.back();
    atacante.premios.pop_back();
    agregar_a_mano(atacante, premio);
  }

  // Si cayó el Activo (slot 0), promover un Pokémon de la banca
  if (slot_idx == 0) {
    for (int i = 1; i < 6; ++i) {
      if (defensor.campo[i].ocupado()) {
        intercambiar_slots_campo(defensor, 0, i);
        break;
      }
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

  // 2. Modificadores del Atacante (Herramienta unida + objetos de turno)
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

  // 3. Debilidad y Resistencia (en el Pokemon Activo)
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

  // 4. Habilidades Pasivas del Defensor en todo su campo (sin hardcodear
  // cartas)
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

// Ejecuta un ataque completo con todos sus efectos secundarios
void ejecutar_ataque(EstadoJugador &atacante, EstadoJugador &defensor,
                     int indice_ataque, bn::random &random) {
  SlotPokemon &slot_atk = atacante.campo[0];
  SlotPokemon &slot_def = defensor.campo[0];
  if (!slot_atk.ocupado() || !slot_def.ocupado()) {
    return;
  }

  IdCarta id_atk = slot_atk.id_carta();
  IdCarta carta_origen_ataque = id_atk;
  int idx_ataque_real = indice_ataque;

  // Si el ataque copia el mejor ataque de un Golpe Fusion en Banca
  if (obtener_info_carta(id_atk)
          .ataques[indice_ataque]
          .copia_ataque_banca_fusion) {
    int16_t mejor_danho = -1;
    for (int i = 1; i < 6; ++i) {
      if (atacante.campo[i].ocupado()) {
        IdCarta id_banca = atacante.campo[i].id_carta();
        const InfoCarta &info_b = obtener_info_carta(id_banca);
        if (info_b.es_golpe_fusion() && id_banca != id_atk) {
          for (int a = 0; a < info_b.num_ataques; ++a) {
            int16_t d =
                calcular_danho_ataque(atacante, 0, defensor, 0, id_banca, a);
            if (d > mejor_danho) {
              mejor_danho = d;
              carta_origen_ataque = id_banca;
              idx_ataque_real = a;
            }
          }
        }
      }
    }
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
    ataque_ejecutado.on_post_ataque(atacante, defensor, 0, random);
  }
  if (ataque_ejecutado.bloquea_proximo_turno) {
    slot_atk.marcar_no_puede_atacar(true);
  }

  // Verificar si el defensor cayó debilitado
  if (slot_def.obtener_ps_restantes() <= 0) {
    debilitar_slot(defensor, 0, atacante);
  }
}

// ============================================================================
// NAVEGACIÓN DEL CURSOR EN EL TABLERO (Sin copias por valor en la pila)
// ============================================================================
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

  return res;
}

// ============================================================================
// SELECTOR INTERACTIVO DE OBJETIVO EN EL CAMPO
// ============================================================================
int seleccionar_slot_campo(EstadoJugador &j_hum, EstadoJugador &j_opo,
                           bn::sprite_ptr &flecha, int condicion,
                           bool solo_banca = false) {
  espera_a_soltado();

  bn::fixed_point pos_inicial = flecha.position();
  int idx_inicio =
      (condicion == DE_JUEGO_O) ? (solo_banca ? 7 : 6) : (solo_banca ? 1 : 0);
  flecha.set_position(POS_TABLERO[idx_inicio]);

  bn::sprite_palette_ptr paleta_original = flecha.palette();
  flecha.set_palette(bn::sprite_palette_items::p_flecha_alt);

  while (true) {
    if (bn::keypad::b_pressed()) {
      espera_b_soltado();
      flecha.set_position(pos_inicial);
      flecha.set_palette(paleta_original);
      return -1;
    }

    if (bn::keypad::up_pressed()) {
      flecha.set_position(mas_cercano(flecha.position(), j_hum, j_opo, ARRIBA));
    } else if (bn::keypad::down_pressed()) {
      flecha.set_position(mas_cercano(flecha.position(), j_hum, j_opo, ABAJO));
    } else if (bn::keypad::right_pressed()) {
      flecha.set_position(
          mas_cercano(flecha.position(), j_hum, j_opo, DERECHA));
    } else if (bn::keypad::left_pressed()) {
      flecha.set_position(
          mas_cercano(flecha.position(), j_hum, j_opo, IZQUIERDA));
    }

    if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      if (condicion == DE_JUEGO_J) {
        int inicio = solo_banca ? 1 : 0;
        for (int s = inicio; s < 6; ++s) {
          if (flecha.position() == POS_TABLERO[s] && j_hum.campo[s].ocupado()) {
            flecha.set_palette(paleta_original);
            flecha.set_position(POS_TABLERO[0]);
            return s;
          }
        }
      } else if (condicion == DE_JUEGO_O) {
        int inicio = solo_banca ? 1 : 0;
        for (int s = inicio; s < 6; ++s) {
          if (flecha.position() == POS_TABLERO[6 + s] &&
              j_opo.campo[s].ocupado()) {
            flecha.set_palette(paleta_original);
            flecha.set_position(POS_TABLERO[0]);
            return s;
          }
        }
      }
    }

    bn::core::update();
  }
}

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
  bn::sprite_ptr boton = bn::sprite_items::boton_usar.create_sprite(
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
        boton.set_visible(false);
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

      // 3. ENERGIA BASICA
      if (info.tipo1 == ENERGIAS_BASICA) {
        if (j_hum.energia_unida_este_turno) {
          mostrar_anuncio("Ya uniste energia este turno", 45);
          break;
        }
        boton.set_visible(false);
        int slot_obj =
            seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_J, false);
        if (slot_obj != -1) {
          quitar_de_mano(j_hum, indice_mano);
          j_hum.campo[slot_obj].agrega_mini_energia(
              info.tipo2, pos_slot_campo(JUGADOR, slot_obj));
          j_hum.energia_unida_este_turno = true;

          // Efecto de Estadio: Viejo Cementerio (20 daño si no es Psíquico)
          if (estadio_activo == VIEJO_CEMENTERIO &&
              obtener_info_carta(j_hum.campo[slot_obj].id_carta()).tipo2 !=
                  PSIQUICO) {
            j_hum.campo[slot_obj].recibir_danho(20);
            mostrar_anuncio("Viejo Cementerio: -20 PS", 45);
          }
          return true;
        }
        break;
      }

      // 4. CARTAS DE ENTRENADOR (OBJETO, PARTIDARIO, ESTADIO)
      if (info.tipo1 == NO_POKEMON) {
        if (info.tipo2 == PARTIDARIO && j_hum.partidario_usado_este_turno) {
          mostrar_anuncio("Solo 1 Partidario por turno", 45);
          break;
        }

        // --- ESTADIO: Viejo Cementerio ---
        if (id == VIEJO_CEMENTERIO) {
          if (estadio_activo == VIEJO_CEMENTERIO) {
            mostrar_anuncio("Estadio ya esta en juego", 45);
            break;
          }
          quitar_de_mano(j_hum, indice_mano);
          estadio_activo = VIEJO_CEMENTERIO;
          sprite_estadio =
              crear_sprite_carta(VIEJO_CEMENTERIO, POS_TABLERO[18].x(),
                                 POS_TABLERO[18].y(), false);
          mostrar_anuncio("Viejo Cementerio en juego!", 45);
          return true;
        }

        // --- HERRAMIENTA: Cinturon Eleccion ---
        if (id == CINTURON_ELECCION) {
          boton.set_visible(false);
          int slot_obj =
              seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_J, false);
          if (slot_obj != -1 &&
              j_hum.campo[slot_obj].id_herramienta() == CARTA_NINGUNA) {
            quitar_de_mano(j_hum, indice_mano);
            j_hum.campo[slot_obj].unir_herramienta(CINTURON_ELECCION);
            mostrar_anuncio("Cinturon Eleccion unido!", 45);
            return true;
          }
          mostrar_anuncio("Ya tiene una herramienta", 45);
          break;
        }

        // --- OBJETO: Pase de Combate VIP ---
        if (id == PASE_COMBATE_VIP) {
          if (n_turno != 1) {
            mostrar_anuncio("Solo en tu primer turno!", 45);
            break;
          }
          quitar_de_mano(j_hum, indice_mano);
          j_hum.descarte.push_back(id);
          int bajados = 0;
          for (int k = 0; k < 2; ++k) {
            int slot_b = j_hum.primer_slot_libre_banca();
            if (slot_b == -1) {
              break;
            }
            int idx_basico = -1;
            // Prioriza Genesect V o Mew V
            for (int d = 0; d < j_hum.deck.size(); ++d) {
              if (obtener_info_carta(j_hum.deck[d]).es_basico()) {
                idx_basico = d;
                if (j_hum.deck[d] == GENESECT_V || j_hum.deck[d] == MEW_V) {
                  break;
                }
              }
            }
            if (idx_basico != -1) {
              IdCarta b_id = j_hum.deck[idx_basico];
              j_hum.deck.erase(j_hum.deck.begin() + idx_basico);
              j_hum.campo[slot_b].colocar_basico(
                  b_id, pos_slot_campo(JUGADOR, slot_b));
              ++bajados;
            }
          }
          barajear_mazo(j_hum.deck, random);
          mostrar_anuncio(bajados > 0 ? "VIP: Basicos a la Banca!"
                                      : "No habia basicos en mazo",
                          50);
          return true;
        }

        // --- OBJETO: Caramelo Energetico ---
        if (id == CARAMELO_ENERGETICO) {
          quitar_de_mano(j_hum, indice_mano);
          j_hum.descarte.push_back(id);
          ++j_hum.caramelos_energeticos_turno;
          mostrar_anuncio("+30 dano Golpe Fusion!", 45);
          return true;
        }

        // --- OBJETO: Cristal Niebla ---
        if (id == CRISTAL_NIEBLA) {
          quitar_de_mano(j_hum, indice_mano);
          j_hum.descarte.push_back(id);
          int idx_encontrado = -1;
          for (int d = 0; d < j_hum.deck.size(); ++d) {
            const InfoCarta &c_info = obtener_info_carta(j_hum.deck[d]);
            if (c_info.tipo2 == PSIQUICO &&
                (c_info.es_basico() || c_info.tipo1 == ENERGIAS_BASICA)) {
              idx_encontrado = d;
              break;
            }
          }
          if (idx_encontrado != -1) {
            IdCarta encontrada = j_hum.deck[idx_encontrado];
            j_hum.deck.erase(j_hum.deck.begin() + idx_encontrado);
            agregar_a_mano(j_hum, encontrada);
            barajear_mazo(j_hum.deck, random);
            mostrar_anuncio("Cristal Niebla: Carta a mano!", 50);
          } else {
            barajear_mazo(j_hum.deck, random);
            mostrar_anuncio("No se encontro carta Psiquica", 45);
          }
          return true;
        }

        // --- OBJETO: Ultra Ball ---
        if (id == ULTRA_BALL) {
          if (j_hum.mano.size() < 3) {
            mostrar_anuncio("Necesitas 2 cartas mas!", 45);
            break;
          }
          quitar_de_mano(j_hum, indice_mano);
          j_hum.descarte.push_back(id);
          // Descarta 2 cartas de la mano (las ultimas 2)
          for (int k = 0; k < 2; ++k) {
            IdCarta desc = quitar_de_mano(j_hum, j_hum.mano.size() - 1);
            j_hum.descarte.push_back(desc);
          }
          // Busca un Pokemon en el mazo (prioriza Mew VMAX si hay Mew V en
          // campo, sino Genesect V / Mew V)
          bool tiene_mew_v = false;
          for (int s = 0; s < 6; ++s) {
            if (j_hum.campo[s].id_carta() == MEW_V) {
              tiene_mew_v = true;
            }
          }
          int idx_poke = -1;
          for (int d = 0; d < j_hum.deck.size(); ++d) {
            if (obtener_info_carta(j_hum.deck[d]).es_pokemon()) {
              idx_poke = d;
              if (tiene_mew_v && j_hum.deck[d] == MEW_VMAX) {
                break;
              }
              if (!tiene_mew_v &&
                  (j_hum.deck[d] == MEW_V || j_hum.deck[d] == GENESECT_V)) {
                break;
              }
            }
          }
          if (idx_poke != -1) {
            IdCarta p_id = j_hum.deck[idx_poke];
            j_hum.deck.erase(j_hum.deck.begin() + idx_poke);
            agregar_a_mano(j_hum, p_id);
            bn::string<48> msg = "Ultra Ball: ";
            msg.append(obtener_info_carta(p_id).nombre);
            mostrar_anuncio(msg, 50);
          }
          barajear_mazo(j_hum.deck, random);
          return true;
        }

        // --- OBJETO: Cramobot ---
        if (id == CRAMOBOT) {
          int idx_otro_objeto = -1;
          for (int m = 0; m < j_hum.mano.size(); ++m) {
            if (m != indice_mano) {
              const InfoCarta &m_info = obtener_info_carta(j_hum.mano[m]);
              if (m_info.tipo1 == NO_POKEMON && m_info.tipo2 == OBJETO) {
                idx_otro_objeto = m;
                break;
              }
            }
          }
          if (idx_otro_objeto == -1) {
            mostrar_anuncio("Requiere descartar 1 Objeto", 45);
            break;
          }
          // Quitar primero el mayor indice para no desplazar el otro
          int primero =
              indice_mano > idx_otro_objeto ? indice_mano : idx_otro_objeto;
          int segundo =
              indice_mano > idx_otro_objeto ? idx_otro_objeto : indice_mano;
          j_hum.descarte.push_back(quitar_de_mano(j_hum, primero));
          j_hum.descarte.push_back(quitar_de_mano(j_hum, segundo));

          if (random.get_int(0, 2) == 1 && !j_hum.deck.empty()) {
            robar_cartas(j_hum, sprite_tope_deck_j, 1);
            barajear_mazo(j_hum.deck, random);
            mostrar_anuncio("Cramobot: Cara! +1 carta", 50);
          } else {
            mostrar_anuncio("Cramobot: Cruz! Fallo", 50);
          }
          return true;
        }

        // --- OBJETO: Cambio ---
        if (id == CAMBIO) {
          if (j_hum.cantidad_en_campo() < 2) {
            mostrar_anuncio("No tienes Pokemon en Banca", 45);
            break;
          }
          boton.set_visible(false);
          int slot_banca =
              seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_J, true);
          if (slot_banca > 0) {
            quitar_de_mano(j_hum, indice_mano);
            j_hum.descarte.push_back(id);
            intercambiar_slots_campo(j_hum, 0, slot_banca);
            mostrar_anuncio("Cambio realizado!", 45);
            return true;
          }
          break;
        }

        // --- OBJETO: Cuerda Huida ---
        if (id == CUERDA_HUIDA) {
          if (j_hum.cantidad_en_campo() < 2 && j_opo.cantidad_en_campo() < 2) {
            mostrar_anuncio("Nadie tiene Banca para cambiar", 45);
            break;
          }
          int slot_banca_j = -1;
          if (j_hum.cantidad_en_campo() >= 2) {
            boton.set_visible(false);
            slot_banca_j =
                seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_J, true);
            if (slot_banca_j <= 0) {
              break;
            }
          }
          quitar_de_mano(j_hum, indice_mano);
          j_hum.descarte.push_back(id);
          // El rival cambia primero
          for (int s = 1; s < 6; ++s) {
            if (j_opo.campo[s].ocupado()) {
              intercambiar_slots_campo(j_opo, 0, s);
              break;
            }
          }
          if (slot_banca_j > 0) {
            intercambiar_slots_campo(j_hum, 0, slot_banca_j);
          }
          mostrar_anuncio("Cuerda Huida activada!", 45);
          return true;
        }

        // --- PARTIDARIO: Ordenes de Jefes ---
        if (id == ORDENES_DE_JEFES) {
          if (j_opo.cantidad_en_campo() < 2) {
            mostrar_anuncio("Rival no tiene Banca", 45);
            break;
          }
          boton.set_visible(false);
          int slot_rival =
              seleccionar_slot_campo(j_hum, j_opo, flecha, DE_JUEGO_O, true);
          if (slot_rival > 0) {
            quitar_de_mano(j_hum, indice_mano);
            j_hum.descarte.push_back(id);
            j_hum.partidario_usado_este_turno = true;
            intercambiar_slots_campo(j_opo, 0, slot_rival);
            mostrar_anuncio("Ordenes de Jefes!", 45);
            return true;
          }
          break;
        }

        // --- PARTIDARIO: Brillo de Camila ---
        if (id == BRILLO_DE_CAMILA) {
          if (j_hum.contar_golpe_fusion_en_campo() == 0) {
            mostrar_anuncio("Sin Pokemon Golpe Fusion", 45);
            break;
          }
          quitar_de_mano(j_hum, indice_mano);
          j_hum.descarte.push_back(id);
          j_hum.partidario_usado_este_turno = true;

          int unidas = 0;
          for (int s = 0; s < 6 && unidas < 2; ++s) {
            if (j_hum.campo[s].ocupado() &&
                obtener_info_carta(j_hum.campo[s].id_carta())
                    .es_golpe_fusion()) {
              for (int d = 0; d < j_hum.deck.size(); ++d) {
                if (obtener_info_carta(j_hum.deck[d]).tipo1 ==
                    ENERGIAS_BASICA) {
                  uint8_t t_e = obtener_info_carta(j_hum.deck[d]).tipo2;
                  j_hum.deck.erase(j_hum.deck.begin() + d);
                  j_hum.campo[s].agrega_mini_energia(
                      t_e, pos_slot_campo(JUGADOR, s));
                  ++unidas;
                  break;
                }
              }
            }
          }
          barajear_mazo(j_hum.deck, random);
          mostrar_anuncio(unidas > 0 ? "Brillo de Camila: +Energia!"
                                     : "Sin energias en el mazo",
                          50);
          return true;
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

  // 1. Si es Genesect V y no ha usado su habilidad este turno: Sistema de Golpe
  // Fusión
  if (slot.id_carta() == GENESECT_V && !slot.uso_habilidad()) {
    int objetivo_mano = j_hum.contar_golpe_fusion_en_campo();
    int a_robar = objetivo_mano - j_hum.mano.size();
    if (a_robar > 0 && !j_hum.deck.empty()) {
      slot.marcar_habilidad_usada(true);
      mostrar_anuncio("Genesect V: Sistema Fusion!", 45);
      robar_cartas(j_hum, sprite_tope_deck_j, a_robar);
      if (slot_idx != 0) {
        return false;
      }
    } else if (slot_idx != 0) {
      mostrar_anuncio("Mano llena para Genesect V", 45);
      return false;
    }
  }

  // 2. Si es un Pokémon de la Banca (y no era Genesect V), opción de Retirar al
  // Activo hacia este slot
  if (slot_idx > 0) {
    if (j_hum.retirada_usada_este_turno) {
      mostrar_anuncio("Ya retiraste este turno", 45);
      return false;
    }
    SlotPokemon &activo = j_hum.campo[0];
    uint8_t costo_ret = obtener_info_carta(activo.id_carta()).retirada;
    if (activo.obtener_energias().size() >= costo_ret) {
      for (int c = 0; c < costo_ret; ++c) {
        activo.eliminar_una_energia(pos_slot_campo(JUGADOR, 0));
        if (!j_hum.descarte.full()) {
          j_hum.descarte.push_back(ENERGIA_PSIQUICA);
        }
      }
      intercambiar_slots_campo(j_hum, 0, slot_idx);
      j_hum.retirada_usada_este_turno = true;
      mostrar_anuncio("Pokemon Activo retirado!", 45);
    } else {
      mostrar_anuncio("Falta energia para retirar", 45);
    }
    return false;
  }

  // 3. Si es el Pokémon Activo (slot 0): Verificar si puede atacar
  if (n_turno == 1) {
    mostrar_anuncio("Turno 1: No se puede atacar", 45);
    return false;
  }
  if (slot.bloqueado_atacar()) {
    mostrar_anuncio("Tecno Shock: No puede atacar", 45);
    return false;
  }

  int ataque_elegido = -1;
  for (int a = info.num_ataques - 1; a >= 0; --a) {
    if (slot.puede_pagar_ataque(a)) {
      ataque_elegido = a;
      break;
    }
  }

  if (ataque_elegido == -1) {
    mostrar_anuncio("Energia insuficiente!", 45);
    return false;
  }

  // Confirmar ataque con boton usar
  bn::fixed_point pos_ini = flecha.position();
  bn::sprite_ptr boton = bn::sprite_items::boton_usar.create_sprite(
      flecha.x() + 7, flecha.y() - 7);
  flecha.set_position(flecha.x() + 8, flecha.y() - 12);
  espera_a_soltado();

  while (!bn::keypad::b_pressed()) {
    if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      boton.set_visible(false);
      flecha.set_position(pos_ini);
      ejecutar_ataque(j_hum, j_opo, ataque_elegido, random);
      return true;
    }
    bn::core::update();
  }
  espera_b_soltado();
  flecha.set_position(pos_ini);
  return false;
}

// ============================================================================
// INTELIGENCIA ARTIFICIAL DEL OPONENTE (Utility / Rule-Based AI)
// ============================================================================
void turno_oponente(EstadoJugador &j_opo, EstadoJugador &j_hum,
                    bn::sprite_ptr &carta_o, IdCarta &estadio_activo,
                    bn::optional<bn::sprite_ptr> &sprite_estadio, int n_turno,
                    bn::random &random) {
  j_opo.iniciar_nuevo_turno();
  mostrar_anuncio("Turno del Rival", 50);

  robar_cartas(j_opo, carta_o, 1);
  wait_frames(25);

  // 1. Si es su primer turno y tiene Pase de Combate VIP, lo usa
  for (int i = 0; i < j_opo.mano.size(); ++i) {
    if (j_opo.mano[i] == PASE_COMBATE_VIP && n_turno <= 2) {
      quitar_de_mano(j_opo, i);
      j_opo.descarte.push_back(PASE_COMBATE_VIP);
      mostrar_anuncio("Rival uso Pase Combate VIP", 45);
      for (int k = 0; k < 2; ++k) {
        int slot_b = j_opo.primer_slot_libre_banca();
        if (slot_b == -1) {
          break;
        }
        for (int d = 0; d < j_opo.deck.size(); ++d) {
          if (obtener_info_carta(j_opo.deck[d]).es_basico()) {
            IdCarta b_id = j_opo.deck[d];
            j_opo.deck.erase(j_opo.deck.begin() + d);
            j_opo.campo[slot_b].colocar_basico(
                b_id, pos_slot_campo(OPONENTE, slot_b));
            break;
          }
        }
      }
      barajear_mazo(j_opo.deck, random);
      break;
    }
  }

  // 2. Bajar Pokémon Básicos de la mano a la Banca
  for (int i = j_opo.mano.size() - 1; i >= 0; --i) {
    if (obtener_info_carta(j_opo.mano[i]).es_basico()) {
      int slot_b =
          !j_opo.campo[0].ocupado() ? 0 : j_opo.primer_slot_libre_banca();
      if (slot_b != -1) {
        IdCarta b_id = quitar_de_mano(j_opo, i);
        j_opo.campo[slot_b].colocar_basico(b_id,
                                           pos_slot_campo(OPONENTE, slot_b));
        wait_frames(25);
      }
    }
  }

  // 3. Evolucionar Pokémon en mesa si tiene la evolución en mano
  for (int i = j_opo.mano.size() - 1; i >= 0; --i) {
    const InfoCarta &info_m = obtener_info_carta(j_opo.mano[i]);
    if (info_m.es_pokemon() && info_m.stage > 0) {
      for (int s = 0; s < 6; ++s) {
        if (j_opo.campo[s].ocupado() &&
            j_opo.campo[s].id_carta() == info_m.preevolucion &&
            !j_opo.campo[s].es_recien_jugado()) {
          IdCarta evo_id = quitar_de_mano(j_opo, i);
          j_opo.campo[s].evolucionar(evo_id, pos_slot_campo(OPONENTE, s));
          mostrar_anuncio("Rival evoluciono a Mew VMAX!", 50);
          break;
        }
      }
    }
  }

  // 4. Unir Energía Básica (prioriza al Activo si le falta energía para atacar,
  // si no a Mew V / VMAX en banca)
  for (int i = 0; i < j_opo.mano.size(); ++i) {
    const InfoCarta &info_m = obtener_info_carta(j_opo.mano[i]);
    if (info_m.tipo1 == ENERGIAS_BASICA && !j_opo.energia_unida_este_turno) {
      int slot_destino = 0;
      if (j_opo.campo[0].obtener_energias().size() >= 2) {
        for (int s = 1; s < 6; ++s) {
          if (j_opo.campo[s].ocupado() &&
              j_opo.campo[s].obtener_energias().size() < 2) {
            slot_destino = s;
            break;
          }
        }
      }
      quitar_de_mano(j_opo, i);
      j_opo.campo[slot_destino].agrega_mini_energia(
          info_m.tipo2, pos_slot_campo(OPONENTE, slot_destino));
      j_opo.energia_unida_este_turno = true;
      if (estadio_activo == VIEJO_CEMENTERIO &&
          obtener_info_carta(j_opo.campo[slot_destino].id_carta()).tipo2 !=
              PSIQUICO) {
        j_opo.campo[slot_destino].recibir_danho(20);
      }
      mostrar_anuncio("Rival unio Energia", 40);
      break;
    }
  }

  // 5. Usar Cinturón Elección, Cristal Niebla, Caramelo Energético y Brillo de
  // Camila
  for (int i = j_opo.mano.size() - 1; i >= 0; --i) {
    IdCarta id_m = j_opo.mano[i];
    if (id_m == CINTURON_ELECCION && j_opo.campo[0].ocupado() &&
        j_opo.campo[0].id_herramienta() == CARTA_NINGUNA) {
      quitar_de_mano(j_opo, i);
      j_opo.campo[0].unir_herramienta(CINTURON_ELECCION);
      mostrar_anuncio("Rival unio Cinturon Eleccion", 45);
    } else if (id_m == CARAMELO_ENERGETICO &&
               j_opo.campo[0].puede_pagar_ataque(0)) {
      quitar_de_mano(j_opo, i);
      j_opo.descarte.push_back(CARAMELO_ENERGETICO);
      ++j_opo.caramelos_energeticos_turno;
      mostrar_anuncio("Rival uso Caramelo Energetico", 45);
    } else if (id_m == BRILLO_DE_CAMILA && !j_opo.partidario_usado_este_turno) {
      quitar_de_mano(j_opo, i);
      j_opo.descarte.push_back(BRILLO_DE_CAMILA);
      j_opo.partidario_usado_este_turno = true;
      for (int d = 0; d < j_opo.deck.size(); ++d) {
        if (obtener_info_carta(j_opo.deck[d]).tipo1 == ENERGIAS_BASICA) {
          uint8_t t_e = obtener_info_carta(j_opo.deck[d]).tipo2;
          j_opo.deck.erase(j_opo.deck.begin() + d);
          j_opo.campo[0].agrega_mini_energia(t_e, pos_slot_campo(OPONENTE, 0));
          break;
        }
      }
      barajear_mazo(j_opo.deck, random);
      mostrar_anuncio("Rival uso Brillo de Camila", 45);
    } else if (id_m == VIEJO_CEMENTERIO && estadio_activo != VIEJO_CEMENTERIO) {
      quitar_de_mano(j_opo, i);
      estadio_activo = VIEJO_CEMENTERIO;
      sprite_estadio = crear_sprite_carta(VIEJO_CEMENTERIO, POS_TABLERO[18].x(),
                                          POS_TABLERO[18].y(), false);
      mostrar_anuncio("Rival jugo Viejo Cementerio", 45);
    }
  }

  // 6. Activar habilidad de Genesect V en campo si puede robar
  for (int s = 0; s < 6; ++s) {
    if (j_opo.campo[s].ocupado() && j_opo.campo[s].id_carta() == GENESECT_V &&
        !j_opo.campo[s].uso_habilidad()) {
      int obj = j_opo.contar_golpe_fusion_en_campo();
      int robar = obj - j_opo.mano.size();
      if (robar > 0 && !j_opo.deck.empty()) {
        j_opo.campo[s].marcar_habilidad_usada(true);
        mostrar_anuncio("Rival: Sistema Golpe Fusion", 45);
        robar_cartas(j_opo, carta_o, robar);
      }
    }
  }

  // 7. Fase de Ataque de la IA
  SlotPokemon &activo_ia = j_opo.campo[0];
  if (activo_ia.ocupado() && !activo_ia.bloqueado_atacar()) {
    const InfoCarta &info_act = obtener_info_carta(activo_ia.id_carta());
    int mejor_ataque = -1;
    for (int a = info_act.num_ataques - 1; a >= 0; --a) {
      if (activo_ia.puede_pagar_ataque(a)) {
        mejor_ataque = a;
        break;
      }
    }
    if (mejor_ataque != -1) {
      ejecutar_ataque(j_opo, j_hum, mejor_ataque, random);
    } else {
      mostrar_anuncio("Rival termina su turno", 40);
    }
  } else {
    mostrar_anuncio("Rival termina su turno", 40);
  }
}

// ============================================================================
// SETEO INICIAL (Colocar Pokémon Básicos antes de empezar la partida)
// ============================================================================
void seteo_inicial(EstadoJugador &j_hum, EstadoJugador &j_opo,
                   bn::random &random) {
  // 1. La IA busca su primer Pokémon Básico en mano (sin asumir el índice 4)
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
  bn::sprite_text_generator text(common::variable_8x8_sprite_font);
  text.set_bg_priority(0);
  text.generate(-65, 0, "Coloca tus Pokémon Básicos", anuncio);

  bn::vector<bn::sprite_ptr, 16> nombre_carta_selec;
  bn::sprite_text_generator small_text(common::variable_8x8_sprite_font);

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
      nombre_carta_selec.clear();
      if (cursor_info.carta != CARTA_NINGUNA) {
        small_text.generate(-118, 75,
                            obtener_info_carta(cursor_info.carta).nombre,
                            nombre_carta_selec);
      }
      actualizado = false;
    }

    // Botón L: Ver información detallada de la carta (solo si hay una carta
    // válida visible)
    if (bn::keypad::l_pressed() && cursor_info.carta != CARTA_NINGUNA) {
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(false);
      }
      for (bn::sprite_ptr &s : nombre_carta_selec) {
        s.set_visible(false);
      }
      flecha.set_visible(false);
      ocultar_sprites_tablero(j_hum, j_opo, true);

      mostrar_informacion(cursor_info.carta);

      ocultar_sprites_tablero(j_hum, j_opo, false);
      flecha.set_visible(true);
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(true);
      }
      for (bn::sprite_ptr &s : nombre_carta_selec) {
        s.set_visible(true);
      }
    }

    // Botón A en la mano: colocar básico
    if (bn::keypad::a_pressed() && cursor_info.indice_mano_j != -1) {
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(false);
      }
      intentar_jugar_carta_mano(j_hum, j_opo, cursor_info.indice_mano_j, flecha,
                                dummy_deck, estadio_dummy, sprite_estadio_dummy,
                                0, random);
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(true);
      }
      actualizado = true;
    }

    // Botón B o START cuando ya hay un Pokémon Activo: confirmar "Listo"
    if ((bn::keypad::b_pressed() || bn::keypad::start_pressed()) &&
        j_hum.campo[0].ocupado()) {
      espera_b_soltado();
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(false);
      }
      bn::fixed_point pos_prev = flecha.position();
      bn::sprite_ptr boton = bn::sprite_items::boton_listo.create_sprite(25, 0);
      flecha.set_position(25, -5);

      while (!bn::keypad::b_pressed()) {
        if (bn::keypad::a_pressed()) {
          espera_a_soltado();
          return;
        }
        bn::core::update();
      }
      espera_b_soltado();
      flecha.set_position(pos_prev);
      for (bn::sprite_ptr &s : anuncio) {
        s.set_visible(true);
      }
    }

    bn::core::update();
  }
}

// ============================================================================
// TURNO DEL JUGADOR HUMANO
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

  bn::vector<bn::sprite_ptr, 16> nombre_carta_selec;
  bn::sprite_text_generator small_text(common::variable_8x8_sprite_font);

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
      nombre_carta_selec.clear();

      if (cursor_info.slot_campo_j != -1) {
        const SlotPokemon &s = j_hum.campo[cursor_info.slot_campo_j];
        bn::string<48> etiqueta = obtener_info_carta(s.id_carta()).nombre;
        etiqueta.append(" ");
        etiqueta.append(bn::to_string<16>(s.obtener_ps_restantes()));
        etiqueta.append("PS");
        small_text.generate(-118, 75, etiqueta, nombre_carta_selec);
      } else if (cursor_info.slot_campo_o != -1) {
        const SlotPokemon &s = j_opo.campo[cursor_info.slot_campo_o];
        bn::string<48> etiqueta = obtener_info_carta(s.id_carta()).nombre;
        etiqueta.append(" ");
        etiqueta.append(bn::to_string<16>(s.obtener_ps_restantes()));
        etiqueta.append("PS");
        small_text.generate(-118, 75, etiqueta, nombre_carta_selec);
      } else if (cursor_info.carta != CARTA_NINGUNA) {
        small_text.generate(-118, 75,
                            obtener_info_carta(cursor_info.carta).nombre,
                            nombre_carta_selec);
      } else if (cursor_info.es_mano_oponente) {
        small_text.generate(-118, 75, "Mano del Rival", nombre_carta_selec);
      }
      actualizado = false;
    }

    // Botón L: Mostrar información de la carta seleccionada
    if (bn::keypad::l_pressed() && cursor_info.carta != CARTA_NINGUNA) {
      for (bn::sprite_ptr &s : nombre_carta_selec) {
        s.set_visible(false);
      }
      flecha.set_visible(false);
      ocultar_sprites_tablero(j_hum, j_opo, true);

      mostrar_informacion(cursor_info.carta);

      ocultar_sprites_tablero(j_hum, j_opo, false);
      flecha.set_visible(true);
      for (bn::sprite_ptr &s : nombre_carta_selec) {
        s.set_visible(true);
      }
    }

    // Botón START: Terminar turno sin atacar
    if (bn::keypad::start_pressed()) {
      bn::fixed_point pos_prev = flecha.position();
      bn::sprite_ptr boton = bn::sprite_items::boton_listo.create_sprite(25, 0);
      flecha.set_position(25, -5);
      while (!bn::keypad::b_pressed()) {
        if (bn::keypad::a_pressed()) {
          espera_a_soltado();
          return;
        }
        bn::core::update();
      }
      espera_b_soltado();
      flecha.set_position(pos_prev);
    }

    // Botón A: Jugar carta de la mano, usar Pokémon en campo o consultar
    // contadores de zonas
    if (bn::keypad::a_pressed()) {
      espera_a_soltado();
      if (cursor_info.indice_mano_j != -1) {
        intentar_jugar_carta_mano(j_hum, j_opo, cursor_info.indice_mano_j,
                                  flecha, carta_j, estadio_activo,
                                  sprite_estadio, n_turno, random);
        actualizado = true;
      } else if (cursor_info.slot_campo_j != -1) {
        bool termino_turno = interactuar_slot_campo_jugador(
            j_hum, j_opo, cursor_info.slot_campo_j, flecha, carta_j, n_turno,
            random);
        if (termino_turno) {
          return;
        }
        actualizado = true;
      } else {
        // Consulta de cantidad de cartas en Deck / Descarte / Premios (con
        // bn::core::update() corregido)
        int informacion = -1;
        if (flecha.position() == POS_TABLERO[12]) {
          informacion = j_hum.deck.size();
        } else if (flecha.position() == POS_TABLERO[13]) {
          informacion = j_opo.deck.size();
        } else if (flecha.position() == POS_TABLERO[14]) {
          informacion = j_hum.descarte.size();
        } else if (flecha.position() == POS_TABLERO[15]) {
          informacion = j_opo.descarte.size();
        } else if (flecha.position() == POS_TABLERO[16]) {
          informacion = j_hum.premios.size();
        } else if (flecha.position() == POS_TABLERO[17]) {
          informacion = j_opo.premios.size();
        }

        if (informacion != -1) {
          bn::vector<bn::sprite_ptr, 4> texto_informacion;
          bn::sprite_text_generator text_i(common::variable_8x8_sprite_font);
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
  for (int pass = 0; pass < 3; ++pass) {
    for (int i = 0; i < n; ++i) {
      int j = random.get_int(0, n);
      if (j >= n) {
        j = n - 1;
      }
      IdCarta temp = deck[i];
      deck[i] = deck[j];
      deck[j] = temp;
    }
  }
}

// ============================================================================
// FUNCIÓN PRINCIPAL DE COMBATE
// ============================================================================
void combate(const bn::vector<IdCarta, 60> &mazo_inicial_j,
             const bn::vector<IdCarta, 60> &mazo_inicial_o,
             bn::random &random) {
  bn::regular_bg_ptr fondo = bn::regular_bg_items::playmat.create_bg(0, 0);

  EstadoJugador jugador;
  jugador.quien = JUGADOR;
  jugador.deck = mazo_inicial_j;

  EstadoJugador oponente;
  oponente.quien = OPONENTE;
  oponente.deck = mazo_inicial_o;

  bn::sprite_ptr jugador_inferior =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[12]);
  bn::sprite_ptr jugador_superior =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[12]);

  bn::sprite_ptr oponente_inferior =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[13]);
  bn::sprite_ptr oponente_superior =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[13]);

  // Barajeo y mano inicial del jugador (con Mulligan automático si no hay
  // básicos)
  barajear_mazo(jugador.deck, random);
  robar_cartas(jugador, jugador_superior, 7);
  while (!mano_tiene_basico(jugador)) {
    mostrar_anuncio("No tienes Pokemon basicos", 60);
    while (!jugador.mano.empty()) {
      jugador.deck.push_back(jugador.mano.back());
      jugador.mano.pop_back();
    }
    jugador.mano_sprites.clear();
    barajear_mazo(jugador.deck, random);
    robar_cartas(jugador, jugador_superior, 7);
  }

  // Barajeo y mano inicial del oponente
  barajear_mazo(oponente.deck, random);
  robar_cartas(oponente, oponente_superior, 7);
  while (!mano_tiene_basico(oponente)) {
    mostrar_anuncio("Rival no tiene basicos", 60);
    while (!oponente.mano.empty()) {
      oponente.deck.push_back(oponente.mano.back());
      oponente.mano.pop_back();
    }
    oponente.mano_sprites.clear();
    barajear_mazo(oponente.deck, random);
    robar_cartas(oponente, oponente_superior, 7);
  }

  // Colocar 6 premios para cada jugador
  for (int i = 0; i < 6 && !jugador.deck.empty(); ++i) {
    jugador.premios.push_back(jugador.deck.back());
    jugador.deck.pop_back();
  }
  bn::sprite_ptr jugador_premios =
      bn::sprite_items::carta_back.create_sprite(POS_TABLERO[16]);

  for (int i = 0; i < 6 && !oponente.deck.empty(); ++i) {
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

  // Bucle principal de turnos
  while (true) {
    // Verificar condiciones de victoria/derrota antes del turno
    if (jugador.deck.empty()) {
      mostrar_anuncio("Sin cartas en mazo: Derrota!", 120);
      return;
    }
    turno_jugador(jugador, oponente, jugador_superior, estadio_activo,
                  sprite_estadio, n_turno, random);

    if (jugador.premios.empty() || !oponente.campo[0].ocupado()) {
      mostrar_anuncio("VICTORIA! Ganaste el duelo!", 150);
      return;
    }

    ++n_turno;

    if (oponente.deck.empty()) {
      mostrar_anuncio("Rival sin mazo: VICTORIA!", 150);
      return;
    }
    turno_oponente(oponente, jugador, oponente_superior, estadio_activo,
                   sprite_estadio, n_turno, random);

    if (oponente.premios.empty() || !jugador.campo[0].ocupado()) {
      mostrar_anuncio("DERROTA! El rival gano", 150);
      return;
    }

    ++n_turno;
    bn::core::update();
  }
}
