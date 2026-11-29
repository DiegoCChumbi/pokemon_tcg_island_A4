#include "base_datos_cartas.h"
#include "bn_random.h"
#include "bn_string.h"
#include "funciones_combate.h"

// Sprites de arte de cada carta (en ROM)
#include "bn_sprite_items_brillo_de_camila.h"
#include "bn_sprite_items_cambio.h"
#include "bn_sprite_items_caramelo_energetico.h"
#include "bn_sprite_items_cinturon_eleccion.h"
#include "bn_sprite_items_cramobot.h"
#include "bn_sprite_items_cristal_niebla.h"
#include "bn_sprite_items_cuerda_huida.h"
#include "bn_sprite_items_deoxys.h"
#include "bn_sprite_items_genesect_v.h"
#include "bn_sprite_items_meloetta.h"
#include "bn_sprite_items_mew_v.h"
#include "bn_sprite_items_mew_vmax.h"
#include "bn_sprite_items_ordenes_de_jefes.h"
#include "bn_sprite_items_oricorio.h"
#include "bn_sprite_items_pase_de_combate_vip.h"
#include "bn_sprite_items_ultra_ball.h"
#include "bn_sprite_items_viejo_cementerio.h"

namespace {

// ============================================================================
// PREDICADOS DE FILTRADO REUTILIZABLES
// ============================================================================

bool filtro_energia_basica(const InfoCarta &info) {
  return info.tipo1 == ENERGIAS_BASICA;
}

bool filtro_energia_golpe_fusion(const InfoCarta &info) {
  return info.id == ENERGIA_GOLPE_FUSION;
}

bool filtro_pokemon_basico(const InfoCarta &info) { return info.es_basico(); }

bool filtro_es_pokemon(const InfoCarta &info) { return info.es_pokemon(); }

bool filtro_carta_objeto(const InfoCarta &info) {
  return info.tipo1 == NO_POKEMON && info.tipo2 == OBJETO;
}

bool filtro_cristal_niebla(const InfoCarta &info) {
  return info.tipo2 == PSIQUICO &&
         (info.es_basico() || info.tipo1 == ENERGIAS_BASICA);
}

bool filtro_slot_golpe_fusion(const SlotPokemon &slot) {
  return slot.ocupado() && obtener_info_carta(slot.id_carta()).es_golpe_fusion();
}

bool filtro_slot_con_ps(const SlotPokemon &slot) {
  return slot.ocupado() && slot.obtener_ps_restantes() > 0;
}

// ============================================================================
// EFECTOS DE CARTAS (Viven junto a la definicion de cada carta)
// ============================================================================

void efecto_mezcla_energia(EstadoJugador &atacante, EstadoJugador &defensor,
                           int /*slot_atacante*/, bn::sprite_ptr &flecha,
                           bn::random &random) {
  int idx_energia = elegir_carta_deck(atacante, defensor, flecha,
                                      filtro_energia_basica,
                                      "Mezcla: Elige Energia", true);
  if (idx_energia != -1) {
    int slot_obj = elegir_objetivo_campo(atacante, defensor, flecha, DE_JUEGO_J,
                                         false, filtro_slot_golpe_fusion, true);
    if (slot_obj != -1) {
      uint8_t tipo_e = obtener_info_carta(atacante.deck[idx_energia]).tipo2;
      atacante.deck.erase(atacante.deck.begin() + idx_energia);
      atacante.unir_energia_a_slot(slot_obj, tipo_e);
      mostrar_anuncio("Energia unida!", 40);
    }
  }
  barajear_mazo(atacante.deck, random);
}

void efecto_salto_psiquico(EstadoJugador &atacante, EstadoJugador &defensor,
                           int slot_atacante, bn::sprite_ptr &flecha,
                           bn::random &random) {
  if (atacante.cantidad_en_campo() < 2) {
    return;
  }
  bool devolver = (atacante.quien == JUGADOR)
                      ? confirmar_accion("Devolver Pokemon al mazo?")
                      : false;
  if (!devolver) {
    return;
  }

  SlotPokemon &slot = atacante.campo[slot_atacante];
  if (!slot.ocupado()) {
    return;
  }
  if (!atacante.deck.full()) {
    atacante.deck.push_back(slot.id_carta());
  }
  if (slot.id_preevolucion() != CARTA_NINGUNA && !atacante.deck.full()) {
    atacante.deck.push_back(slot.id_preevolucion());
  }
  if (slot.id_herramienta() != CARTA_NINGUNA && !atacante.deck.full()) {
    atacante.deck.push_back(slot.id_herramienta());
  }
  for (uint8_t tipo_e : slot.obtener_energias()) {
    if (tipo_e == PSIQUICO && !atacante.deck.full()) {
      atacante.deck.push_back(ENERGIA_PSIQUICA);
    }
  }
  slot.limpiar();
  barajear_mazo(atacante.deck, random);

  mostrar_anuncio("Elige nuevo Activo", 35);
  int nuevo_activo = elegir_objetivo_campo(atacante, defensor, flecha,
                                           DE_JUEGO_J, true, nullptr, false);
  if (nuevo_activo > 0) {
    intercambiar_slots_campo(atacante, 0, nuevo_activo);
  }
}

void efecto_gotas_brillantes(EstadoJugador &atacante, EstadoJugador &defensor,
                             int /*slot_atacante*/, bn::sprite_ptr &flecha,
                             bn::random & /*random*/) {
  for (int c = 0; c < 5; ++c) {
    bool hay_vivos = false;
    for (int s = 0; s < 6; ++s) {
      if (filtro_slot_con_ps(defensor.campo[s])) {
        hay_vivos = true;
        break;
      }
    }
    if (!hay_vivos) {
      break;
    }

    int slot_obj = -1;
    if (atacante.quien == JUGADOR) {
      bn::string<24> msg = "Contador ";
      msg.append(bn::to_string<8>(c + 1));
      msg.append("/5 (+10)");
      slot_obj = elegir_objetivo_campo(atacante, defensor, flecha, DE_JUEGO_O,
                                       false, filtro_slot_con_ps, false, -1,
                                       msg);
    } else {
      slot_obj = elegir_objetivo_campo(atacante, defensor, flecha, DE_JUEGO_O,
                                       false, filtro_slot_con_ps, false);
    }
    if (slot_obj != -1) {
      defensor.campo[slot_obj].recibir_danho(10);
    }
  }

  for (int s = 5; s >= 0; --s) {
    if (defensor.campo[s].ocupado() &&
        defensor.campo[s].obtener_ps_restantes() <= 0) {
      debilitar_slot(defensor, s, atacante, &flecha);
    }
  }
}

AtaqueResuelto resolver_golpe_fusion_cruzado(EstadoJugador &atacante,
                                             EstadoJugador &defensor,
                                             IdCarta carta_actual,
                                             int indice_actual,
                                             bn::sprite_ptr &flecha) {
  AtaqueResuelto res{carta_actual, indice_actual};

  if (atacante.quien == JUGADOR) {
    AtaqueResuelto opciones[10];
    const char *etiquetas[10];
    int num_opciones = 0;

    for (int i = 1; i < 6; ++i) {
      if (!atacante.campo[i].ocupado()) {
        continue;
      }
      IdCarta id_b = atacante.campo[i].id_carta();
      const InfoCarta &info_b = obtener_info_carta(id_b);
      if (!info_b.es_golpe_fusion()) {
        continue;
      }
      for (int a = 0; a < info_b.num_ataques; ++a) {
        if (id_b == carta_actual && a == indice_actual) {
          continue;
        }
        bool duplicado = false;
        for (int k = 0; k < num_opciones; ++k) {
          if (opciones[k].carta_origen == id_b &&
              opciones[k].indice_ataque == a) {
            duplicado = true;
            break;
          }
        }
        if (!duplicado && num_opciones < 10) {
          opciones[num_opciones] = {id_b, a};
          etiquetas[num_opciones] = info_b.ataques[a].nombre_ataque;
          ++num_opciones;
        }
      }
    }

    if (num_opciones == 0) {
      mostrar_anuncio("Sin ataques en Banca", 40);
      return {CARTA_NINGUNA, -1};
    }

    int elegido = elegir_opcion_menu_derecha(etiquetas, num_opciones, flecha);
    if (elegido < 0) {
      return {CARTA_NINGUNA, -1};
    }
    return opciones[elegido];
  }

  int16_t mejor_danho = -1;
  for (int i = 1; i < 6; ++i) {
    if (!atacante.campo[i].ocupado()) {
      continue;
    }
    IdCarta id_banca = atacante.campo[i].id_carta();
    const InfoCarta &info_b = obtener_info_carta(id_banca);
    if (info_b.es_golpe_fusion() && id_banca != carta_actual) {
      for (int a = 0; a < info_b.num_ataques; ++a) {
        int16_t d =
            calcular_danho_ataque(atacante, 0, defensor, 0, id_banca, a);
        if (d > mejor_danho) {
          mejor_danho = d;
          res.carta_origen = id_banca;
          res.indice_ataque = a;
        }
      }
    }
  }
  return res;
}

void efecto_eco_melodioso(ContextoAtaque &ctx) {
  ctx.danho = int16_t(70 * ctx.atacante.contar_energias_golpe_fusion_en_campo());
}

void efecto_impulso_fotonico(ContextoAtaque &ctx) {
  if (!ctx.atacante.campo[ctx.slot_atacante].obtener_energias().empty()) {
    ctx.danho += 80;
  }
}

void pasiva_cinturon_eleccion(ContextoAtaque &ctx) {
  if (ctx.slot_defensor == 0) {
    const InfoCarta &info_def =
        obtener_info_carta(ctx.defensor.campo[0].id_carta());
    if (info_def.es_v_o_vmax()) {
      ctx.danho += 30;
    }
  }
}

void pasiva_leccion_fervor(ContextoAtaque &ctx) {
  const InfoCarta &info_def =
      obtener_info_carta(ctx.defensor.campo[ctx.slot_defensor].id_carta());
  if (info_def.es_golpe_fusion()) {
    ctx.danho -= 20;
  }
}

// --- Habilidades Activas ---
bool habilidad_sistema_golpe_fusion(ContextoCarta &ctx, int slot_origen) {
  SlotPokemon &slot = ctx.jugador.campo[slot_origen];
  int objetivo_mano = ctx.jugador.contar_golpe_fusion_en_campo();
  int a_robar = objetivo_mano - ctx.jugador.mano.size();
  if (a_robar > 0 && !ctx.jugador.deck.empty()) {
    slot.marcar_habilidad_usada(true);
    mostrar_anuncio("Genesect V: Sistema Fusion!", 45);
    robar_cartas(ctx.jugador, ctx.sprite_tope_deck, a_robar);
    return true;
  }
  if (slot_origen != 0) {
    mostrar_anuncio("Mano llena para Genesect V", 45);
  }
  return false;
}

// --- Estadios ---
void estadio_viejo_cementerio_energia(EstadoJugador &jug, int slot_objetivo) {
  if (obtener_info_carta(jug.campo[slot_objetivo].id_carta()).tipo2 !=
      PSIQUICO) {
    jug.campo[slot_objetivo].recibir_danho(20);
    mostrar_anuncio("Viejo Cementerio: -20 PS", 45);
  }
}

// --- Entrenadores (Objetos y Partidarios) ---
bool jugar_pase_combate_vip(ContextoCarta &ctx) {
  if (ctx.n_turno > 2) {
    if (ctx.jugador.quien == JUGADOR) {
      mostrar_anuncio("Solo en tu primer turno!", 45);
    }
    return false;
  }
  if (ctx.jugador.primer_slot_libre_banca() == -1) {
    if (ctx.jugador.quien == JUGADOR) {
      mostrar_anuncio("Tu Banca esta llena!", 45);
    }
    return false;
  }
  ctx.boton_usar.reset();
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  int bajados = 0;
  for (int k = 0; k < 2; ++k) {
    int slot_b = ctx.jugador.primer_slot_libre_banca();
    if (slot_b == -1) {
      break;
    }
    int idx_basico = elegir_carta_deck(ctx.jugador, ctx.oponente, ctx.flecha,
                                       filtro_pokemon_basico,
                                       k == 0 ? "VIP: Basico 1/2"
                                              : "VIP: Basico 2/2",
                                       true);
    if (idx_basico == -1) {
      break;
    }
    IdCarta b_id = ctx.jugador.deck[idx_basico];
    ctx.jugador.deck.erase(ctx.jugador.deck.begin() + idx_basico);
    colocar_basico_en_campo(ctx.jugador, slot_b, b_id);
    ++bajados;
  }
  barajear_mazo(ctx.jugador.deck, ctx.random);
  mostrar_anuncio(bajados > 0 ? "VIP: Basicos a la Banca!"
                              : "VIP: Sin basicos elegidos",
                  50);
  return true;
}

bool jugar_ordenes_de_jefes(ContextoCarta &ctx) {
  if (ctx.oponente.cantidad_en_campo() < 2) {
    if (ctx.jugador.quien == JUGADOR) {
      mostrar_anuncio("Rival no tiene Banca", 45);
    }
    return false;
  }
  ctx.boton_usar.reset();
  int slot_rival = elegir_objetivo_campo(ctx.jugador, ctx.oponente, ctx.flecha,
                                         DE_JUEGO_O, true);
  if (slot_rival <= 0) {
    return false;
  }
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  intercambiar_slots_campo(ctx.oponente, 0, slot_rival);
  mostrar_anuncio("Ordenes de Jefes!", 45);
  return true;
}

bool jugar_cramobot(ContextoCarta &ctx) {
  bool tiene_otro_objeto = false;
  for (int m = 0; m < ctx.jugador.mano.size(); ++m) {
    if (m != ctx.indice_mano &&
        filtro_carta_objeto(obtener_info_carta(ctx.jugador.mano[m]))) {
      tiene_otro_objeto = true;
      break;
    }
  }
  if (!tiene_otro_objeto) {
    if (ctx.jugador.quien == JUGADOR) {
      mostrar_anuncio("Requiere descartar 1 Objeto", 45);
    }
    return false;
  }

  ctx.boton_usar.reset();
  int idx_otro_objeto = elegir_carta_mano(
      ctx.jugador, ctx.oponente, ctx.flecha, ctx.indice_mano, -1,
      filtro_carta_objeto, "Cramobot: Descarta 1 Objeto");
  if (idx_otro_objeto == -1) {
    return false;
  }

  int primero =
      ctx.indice_mano > idx_otro_objeto ? ctx.indice_mano : idx_otro_objeto;
  int segundo =
      ctx.indice_mano > idx_otro_objeto ? idx_otro_objeto : ctx.indice_mano;
  ctx.jugador.descarte.push_back(quitar_de_mano(ctx.jugador, primero));
  ctx.jugador.descarte.push_back(quitar_de_mano(ctx.jugador, segundo));

  if (lanzar_moneda(ctx.random) && !ctx.jugador.deck.empty()) {
    mostrar_anuncio("Cramobot: Cara! Busca 1 carta", 40);
    int idx_buscada = elegir_carta_deck(ctx.jugador, ctx.oponente, ctx.flecha,
                                        nullptr, "Cramobot: Elige 1 carta",
                                        true);
    if (idx_buscada != -1) {
      IdCarta elegida = ctx.jugador.deck[idx_buscada];
      ctx.jugador.deck.erase(ctx.jugador.deck.begin() + idx_buscada);
      agregar_a_mano(ctx.jugador, elegida);
    }
    barajear_mazo(ctx.jugador.deck, ctx.random);
  } else {
    mostrar_anuncio("Cramobot: Cruz! Fallo", 50);
  }
  return true;
}

bool jugar_brillo_de_camila(ContextoCarta &ctx) {
  if (ctx.jugador.contar_golpe_fusion_en_campo() == 0) {
    if (ctx.jugador.quien == JUGADOR) {
      mostrar_anuncio("Sin Pokemon Golpe Fusion", 45);
    }
    return false;
  }
  ctx.boton_usar.reset();
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);

  int unidas = 0;
  int primer_slot = -1;
  int max_fusions = ctx.jugador.contar_golpe_fusion_en_campo();
  int limite = max_fusions < 2 ? max_fusions : 2;

  for (int k = 0; k < limite; ++k) {
    int slot_obj = elegir_objetivo_campo(
        ctx.jugador, ctx.oponente, ctx.flecha, DE_JUEGO_J, false,
        filtro_slot_golpe_fusion, true, primer_slot);
    if (slot_obj == -1) {
      break;
    }
    int idx_energia = elegir_carta_deck(ctx.jugador, ctx.oponente, ctx.flecha,
                                        filtro_energia_golpe_fusion,
                                        "Camila: Elige Energia", true);
    if (idx_energia == -1) {
      break;
    }
    uint8_t t_e = obtener_info_carta(ctx.jugador.deck[idx_energia]).tipo2;
    ctx.jugador.deck.erase(ctx.jugador.deck.begin() + idx_energia);
    ctx.jugador.unir_energia_a_slot(slot_obj, t_e);
    primer_slot = slot_obj;
    ++unidas;
  }
  barajear_mazo(ctx.jugador.deck, ctx.random);
  mostrar_anuncio(unidas > 0 ? "Brillo de Camila: +Energia!"
                             : "Sin energias elegidas",
                  50);
  return true;
}

bool jugar_cuerda_huida(ContextoCarta &ctx) {
  if (ctx.jugador.cantidad_en_campo() < 2 &&
      ctx.oponente.cantidad_en_campo() < 2) {
    if (ctx.jugador.quien == JUGADOR) {
      mostrar_anuncio("Nadie tiene Banca para cambiar", 45);
    }
    return false;
  }
  int slot_banca_j = -1;
  if (ctx.jugador.cantidad_en_campo() >= 2) {
    ctx.boton_usar.reset();
    slot_banca_j = elegir_objetivo_campo(ctx.jugador, ctx.oponente, ctx.flecha,
                                         DE_JUEGO_J, true);
    if (slot_banca_j <= 0) {
      return false;
    }
  }
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  if (ctx.oponente.cantidad_en_campo() >= 2) {
    int slot_banca_o = elegir_objetivo_campo(
        ctx.oponente, ctx.jugador, ctx.flecha, DE_JUEGO_J, true, nullptr, false);
    if (slot_banca_o > 0) {
      intercambiar_slots_campo(ctx.oponente, 0, slot_banca_o);
    }
  }
  if (slot_banca_j > 0) {
    intercambiar_slots_campo(ctx.jugador, 0, slot_banca_j);
  }
  mostrar_anuncio("Cuerda Huida activada!", 45);
  return true;
}

bool jugar_cristal_niebla(ContextoCarta &ctx) {
  ctx.boton_usar.reset();
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  int idx_encontrado = elegir_carta_deck(
      ctx.jugador, ctx.oponente, ctx.flecha, filtro_cristal_niebla,
      "Niebla: Psiquico/Energia", true);
  if (idx_encontrado != -1) {
    IdCarta encontrada = ctx.jugador.deck[idx_encontrado];
    ctx.jugador.deck.erase(ctx.jugador.deck.begin() + idx_encontrado);
    agregar_a_mano(ctx.jugador, encontrada);
    barajear_mazo(ctx.jugador.deck, ctx.random);
    mostrar_anuncio("Cristal Niebla: Carta a mano!", 50);
  } else {
    barajear_mazo(ctx.jugador.deck, ctx.random);
    mostrar_anuncio("No se eligio carta Psiquica", 45);
  }
  return true;
}

bool jugar_caramelo_energetico(ContextoCarta &ctx) {
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  ++ctx.jugador.caramelos_energeticos_turno;
  mostrar_anuncio("+30 dano Golpe Fusion!", 45);
  return true;
}

bool jugar_cambio(ContextoCarta &ctx) {
  if (ctx.jugador.cantidad_en_campo() < 2) {
    if (ctx.jugador.quien == JUGADOR) {
      mostrar_anuncio("No tienes Pokemon en Banca", 45);
    }
    return false;
  }
  ctx.boton_usar.reset();
  int slot_banca = elegir_objetivo_campo(ctx.jugador, ctx.oponente, ctx.flecha,
                                         DE_JUEGO_J, true);
  if (slot_banca <= 0) {
    return false;
  }
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  intercambiar_slots_campo(ctx.jugador, 0, slot_banca);
  mostrar_anuncio("Cambio realizado!", 45);
  return true;
}

bool jugar_ultra_ball(ContextoCarta &ctx) {
  if (ctx.jugador.mano.size() < 3) {
    if (ctx.jugador.quien == JUGADOR) {
      mostrar_anuncio("Necesitas 2 cartas mas!", 45);
    }
    return false;
  }
  ctx.boton_usar.reset();
  int desc1 = elegir_carta_mano(ctx.jugador, ctx.oponente, ctx.flecha,
                                ctx.indice_mano, -1, nullptr,
                                "Ultra Ball: Descarta 1/2");
  if (desc1 == -1) {
    return false;
  }
  int desc2 = elegir_carta_mano(ctx.jugador, ctx.oponente, ctx.flecha,
                                ctx.indice_mano, desc1, nullptr,
                                "Ultra Ball: Descarta 2/2");
  if (desc2 == -1) {
    return false;
  }

  // Ordenar los 3 indices de mayor a menor para no desplazar posiciones al borrar
  int idxs[3] = {ctx.indice_mano, desc1, desc2};
  for (int a = 0; a < 2; ++a) {
    for (int b = a + 1; b < 3; ++b) {
      if (idxs[b] > idxs[a]) {
        int tmp = idxs[a];
        idxs[a] = idxs[b];
        idxs[b] = tmp;
      }
    }
  }
  for (int idx : idxs) {
    ctx.jugador.descarte.push_back(quitar_de_mano(ctx.jugador, idx));
  }

  int idx_poke = elegir_carta_deck(ctx.jugador, ctx.oponente, ctx.flecha,
                                   filtro_es_pokemon, "Ultra Ball: Elige Poke",
                                   true);
  if (idx_poke != -1) {
    IdCarta p_id = ctx.jugador.deck[idx_poke];
    ctx.jugador.deck.erase(ctx.jugador.deck.begin() + idx_poke);
    agregar_a_mano(ctx.jugador, p_id);
    bn::string<48> msg = "Ultra Ball: ";
    msg.append(obtener_info_carta(p_id).nombre);
    mostrar_anuncio(msg, 50);
  }
  barajear_mazo(ctx.jugador.deck, ctx.random);
  return true;
}

// Tabla maestra de cartas en ROM, indexada directamente por IdCarta
constexpr InfoCarta TABLA_CARTAS[TOTAL_CARTAS] = {
    // [CARTA_NINGUNA]
    {CARTA_NINGUNA,
     " ",
     ESPALDA,
     GRATIS,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     0,
     {},
     nullptr,
     0,
     0,
     " "},
    // [MEW_V]
    {MEW_V,
     "Mew V",
     V,
     PSIQUICO,
     0,
     180,
     false,
     CARTA_NINGUNA,
     ARQ_GOLPE_FUSION,
     SINIESTRO,
     LUCHA,
     0,
     2,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     2,
     {{1,
       {PSIQUICO, 0, 0, 0, 0},
       0,
       "Mezcla de Energia",
       false,
       false,
       nullptr,
       nullptr,
       efecto_mezcla_energia},
      {2,
       {PSIQUICO, NORMAL, 0, 0, 0},
       70,
       "Salto Psiquico",
       false,
       false,
       nullptr,
       nullptr,
       efecto_salto_psiquico}},
     &bn::sprite_items::mew_v,
     0,
     64,
     "    Mezcla de Energía\n"
     "Busca en tu baraja 1 carta de Energía y únela a 1 de tus Pokémon Golpe Fusión. Después, baraja las cartas de tu baraja.\n"
     "---\n"
     "    Salto Psíquico  70\n"
     "Puedes poner este Pokémon y todas las cartas unidas a él en tu baraja y barajar todas las cartas."},
    // [MEW_VMAX]
    {MEW_VMAX,
     "Mew VMAX",
     VMAX,
     PSIQUICO,
     1,
     310,
     false,
     MEW_V,
     ARQ_GOLPE_FUSION,
     SINIESTRO,
     LUCHA,
     0,
     3,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     2,
     {{2,
       {NORMAL, NORMAL, 0, 0, 0},
       130,
       "Golpe Fusion Cruzado",
       false,
       false,
       resolver_golpe_fusion_cruzado,
       nullptr,
       nullptr},
      {2,
       {PSIQUICO, PSIQUICO, 0, 0, 0},
       130,
       "Maximilagro",
       true,
       false,
       nullptr,
       nullptr,
       nullptr}},
     &bn::sprite_items::mew_vmax,
     0,
     64,
     "  Golpe Fusión Cruzado\n"
     "Elige 1 de los ataques de tus Pokémon Golpe Fusión en Banca y úsalo para este ataque.\n"
     "---\n"
     "   Maximilagro     130\n"
     "El daño de este ataque no se ve afectado por ningún efecto en el Pokémon Activo de tu rival."},
    // [GENESECT_V]
    {GENESECT_V,
     "Genesect V",
     V_H,
     METAL,
     0,
     190,
     true,
     CARTA_NINGUNA,
     ARQ_GOLPE_FUSION,
     FUEGO,
     PLANTA,
     2,
     2,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     habilidad_sistema_golpe_fusion,
     nullptr,
     1,
     {{3,
       {METAL, METAL, NORMAL, 0, 0},
       210,
       "Tecno Shock",
       false,
       true,
       nullptr,
       nullptr,
       nullptr},
      {0, {0, 0, 0, 0, 0}, 0, "", false, false, nullptr, nullptr, nullptr}},
     &bn::sprite_items::genesect_v,
     0,
     64,
     "HAB: Sistema de Golpe\n"
     "     Fusión\n"
     "Una vez durante tu turno, puedes robar cartas hasta que tengas tantas cartas en tu mano como Pokémon Golpe Fusión tengas en juego.\n"
     "---\n"
     "     Tecno Shock  210\n"
     "Durante tu próximo turno, este Pokémon no puede atacar."},
    // [MELOETTA]
    {MELOETTA,
     "Meloetta",
     NORMAL_C,
     PSIQUICO,
     0,
     90,
     false,
     CARTA_NINGUNA,
     ARQ_GOLPE_FUSION,
     SINIESTRO,
     LUCHA,
     1,
     1,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     1,
     {{2,
       {PSIQUICO, NORMAL, 0, 0, 0},
       70,
       "Eco Melodioso",
       false,
       false,
       nullptr,
       efecto_eco_melodioso,
       nullptr},
      {0, {0, 0, 0, 0, 0}, 0, "", false, false, nullptr, nullptr, nullptr}},
     &bn::sprite_items::meloetta,
     -1,
     50,
     "    Eco Melodioso  x70\n"
     "Este ataque hace 70 puntos de daño por cada Energía Golpe Fusión unida a todos tus Pokémon."},
    // [DEOXYS]
    {DEOXYS,
     "Deoxys",
     NORMAL_C,
     PSIQUICO,
     0,
     120,
     false,
     CARTA_NINGUNA,
     ARQ_GOLPE_TODOS,
     SINIESTRO,
     LUCHA,
     1,
     1,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     1,
     {{3,
       {NORMAL, NORMAL, NORMAL, 0, 0},
       80,
       "Impulso Fotonico",
       false,
       false,
       nullptr,
       efecto_impulso_fotonico,
       nullptr},
      {0, {0, 0, 0, 0, 0}, 0, "", false, false, nullptr, nullptr, nullptr}},
     &bn::sprite_items::deoxys,
     -1,
     50,
     "    Impulso Fotónico 80+\n"
     "Si este Pokémon tiene alguna Energía Golpe Fusión unida a él, este ataque hace 80 de daño más."},
    // [ORICORIO]
    {ORICORIO,
     "Oricorio",
     NORMAL_C_H,
     FUEGO,
     0,
     90,
     true,
     CARTA_NINGUNA,
     ARQ_GOLPE_FUSION,
     AGUA,
     0,
     1,
     1,
     true,
     false,
     nullptr,
     pasiva_leccion_fervor,
     nullptr,
     nullptr,
     nullptr,
     1,
     {{2,
       {FUEGO, NORMAL, 0, 0, 0},
       0,
       "Gotas Brillantes",
       false,
       false,
       nullptr,
       nullptr,
       efecto_gotas_brillantes},
      {0, {0, 0, 0, 0, 0}, 0, "", false, false, nullptr, nullptr, nullptr}},
     &bn::sprite_items::oricorio,
     -1,
     50,
     "HAB: Lección de Fervor\n"
     "Los ataques de los Pokémon de tu rival hacen 20 puntos de daño menos a todos tus Pokémon Golpe Fusión. No puedes aplicar más de 1 habilidad Lección de Fervor a la vez.\n"
     "---\n"
     "    Gotas Brillantes\n"
     "Pon 5 contadores de daño en los Pokémon de tu rival de la manera que desees."},
    // [PASE_COMBATE_VIP]
    {PASE_COMBATE_VIP,
     "Pase de Combate VIP",
     NO_POKEMON,
     OBJETO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_pase_combate_vip,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::pase_de_combate_vip,
     -1,
     50,
     "Puedes jugar esta carta solo durante tu primer turno.\n"
     " \n"
     "Busca en tu baraja hasta 2 Pokémon Básicos y ponlos en tu Banca. Después, baraja las cartas de tu baraja."},
    // [ORDENES_DE_JEFES]
    {ORDENES_DE_JEFES,
     "Órdenes de Jefes",
     NO_POKEMON,
     PARTIDARIO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_ordenes_de_jefes,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::ordenes_de_jefes,
     -1,
     50,
     "Cambia 1 de los Pokémon en Banca de tu rival por su Pokémon Activo."},
    // [CINTURON_ELECCION]
    {CINTURON_ELECCION,
     "Cinturón Elección",
     NO_POKEMON,
     OBJETO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     true,
     pasiva_cinturon_eleccion,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::cinturon_eleccion,
     -1,
     50,
     "Los ataques del Pokémon al que esté unida esta carta hacen 30 puntos de daño más al Pokémon V Activo de tu rival."},
    // [CRAMOBOT]
    {CRAMOBOT,
     "Cramobot",
     NO_POKEMON,
     OBJETO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_cramobot,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::cramobot,
     -1,
     50,
     "Puedes usar esta carta solo si descartas otra carta de Objeto de tu mano.\n"
     " \n"
     "Lanza 1 moneda. Si sale cara, busca en tu baraja 1 carta y ponla en tu mano. Después, baraja tu baraja."},
    // [BRILLO_DE_CAMILA]
    {BRILLO_DE_CAMILA,
     "Brillo de Camila",
     NO_POKEMON,
     PARTIDARIO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_GOLPE_FUSION,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_brillo_de_camila,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::brillo_de_camila,
     -1,
     50,
     "Escoge hasta 2 Pokémon Golpe Fusión. Para cada uno de esos Pokémon, busca en tu baraja 1 carta de Energía y únela a ese Pokémon. Después, baraja las cartas de tu baraja."},
    // [CUERDA_HUIDA]
    {CUERDA_HUIDA,
     "Cuerda Huida",
     NO_POKEMON,
     OBJETO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_cuerda_huida,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::cuerda_huida,
     -1,
     50,
     "Cada jugador cambia a su Pokémon Activo por 1 de sus Pokémon en Banca. (Tu rival lo cambia primero)."},
    // [CRISTAL_NIEBLA]
    {CRISTAL_NIEBLA,
     "Cristal Niebla",
     NO_POKEMON,
     OBJETO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_cristal_niebla,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::cristal_niebla,
     -1,
     50,
     "Busca en tu baraja 1 carta de Energía Psíquica o 1 Pokémon Psíquico Básico y ponlo en tu mano. Después, baraja tu baraja."},
    // [VIEJO_CEMENTERIO]
    {VIEJO_CEMENTERIO,
     "Viejo Cementerio",
     NO_POKEMON,
     ESTADIO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     estadio_viejo_cementerio_energia,
     0,
     {},
     &bn::sprite_items::viejo_cementerio,
     -1,
     50,
     "Cada vez que algún jugador una 1 carta de Energía de su mano a 1 de sus Pokémon no Psíquicos, pon 2 contadores de daño en ese Pokémon."},
    // [CARAMELO_ENERGETICO]
    {CARAMELO_ENERGETICO,
     "Caramelo Energético",
     NO_POKEMON,
     OBJETO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_GOLPE_FUSION,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_caramelo_energetico,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::caramelo_energetico,
     -1,
     50,
     "Durante este turno, los ataques de tus Pokémon Golpe Fusión hacen 30 puntos de daño más al Pokémon Activo de tu rival."},
    // [CAMBIO]
    {CAMBIO,
     "Cambio",
     NO_POKEMON,
     OBJETO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_cambio,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::cambio,
     -1,
     50,
     "Cambia 1 de tus Pokémon de la Banca por tu Pokémon Activo."},
    // [ULTRA_BALL]
    {ULTRA_BALL,
     "Ultra Ball",
     NO_POKEMON,
     OBJETO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     jugar_ultra_ball,
     nullptr,
     nullptr,
     0,
     {},
     &bn::sprite_items::ultra_ball,
     -1,
     50,
     "Descarta 2 cartas de tu mano. Busca en tu baraja un Pokémon y ponlo en tu mano. Después, baraja las cartas de tu baraja."},
    // [ENERGIA_PSIQUICA]
    {ENERGIA_PSIQUICA,
     "Energía Básica Psíquica",
     ENERGIAS_BASICA,
     PSIQUICO,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_NINGUNO,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     0,
     {},
     nullptr,
     0,
     0,
     "Energía Psíquica Básica"},
    // [ENERGIA_GOLPE_FUSION]
    {ENERGIA_GOLPE_FUSION,
     "Energía Golpe Fusión",
     ENERGIAS_ESPECIAL,
     GOLPE_FUSION,
     0,
     0,
     false,
     CARTA_NINGUNA,
     ARQ_GOLPE_FUSION,
     0,
     0,
     0,
     0,
     false,
     false,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     nullptr,
     0,
     {},
     nullptr,
     0,
     0,
     "Esta carta solo puede unirse a Pokémon Golpe Fusión. Si esta carta está unida a cualquier otro Pokémon que no sea un Pokémon Golpe Fusión, descarta esta carta. Mientras esta carta esté unida a 1 Pokémon, proporciona cualquier tipo de Energía, pero proporciona solo 1 Energía a la vez. Evita todos los efectos de las habilidades de tu rival infligidos al Pokémon al que esté unida esta carta."}};

} // namespace

const InfoCarta &obtener_info_carta(IdCarta id) {
  if (id >= TOTAL_CARTAS) {
    return TABLA_CARTAS[CARTA_NINGUNA];
  }
  return TABLA_CARTAS[id];
}
