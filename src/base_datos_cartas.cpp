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
// EFECTOS DE CARTAS (Viven junto a la definicion de cada carta)
// ============================================================================

void efecto_mezcla_energia(EstadoJugador &atacante,
                           EstadoJugador & /*defensor*/, int slot_atacante,
                           bn::random &random) {
  for (int i = 0; i < atacante.deck.size(); ++i) {
    if (obtener_info_carta(atacante.deck[i]).tipo1 == ENERGIAS_BASICA) {
      uint8_t tipo_e = obtener_info_carta(atacante.deck[i]).tipo2;
      atacante.deck.erase(atacante.deck.begin() + i);
      atacante.unir_energia_a_slot(slot_atacante, tipo_e);
      barajear_mazo(atacante.deck, random);
      return;
    }
  }
}

AtaqueResuelto resolver_golpe_fusion_cruzado(const EstadoJugador &atacante,
                                             const EstadoJugador &defensor,
                                             IdCarta carta_actual,
                                             int indice_actual) {
  AtaqueResuelto res{carta_actual, indice_actual};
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
  ctx.danho = int16_t(70 * ctx.atacante.contar_energias_en_campo());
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
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  int bajados = 0;
  for (int k = 0; k < 2; ++k) {
    int slot_b = ctx.jugador.primer_slot_libre_banca();
    if (slot_b == -1) {
      break;
    }
    int idx_basico = -1;
    for (int d = 0; d < ctx.jugador.deck.size(); ++d) {
      if (obtener_info_carta(ctx.jugador.deck[d]).es_basico()) {
        idx_basico = d;
        if (ctx.jugador.deck[d] == GENESECT_V || ctx.jugador.deck[d] == MEW_V) {
          break;
        }
      }
    }
    if (idx_basico != -1) {
      IdCarta b_id = ctx.jugador.deck[idx_basico];
      ctx.jugador.deck.erase(ctx.jugador.deck.begin() + idx_basico);
      colocar_basico_en_campo(ctx.jugador, slot_b, b_id);
      ++bajados;
    }
  }
  barajear_mazo(ctx.jugador.deck, ctx.random);
  mostrar_anuncio(bajados > 0 ? "VIP: Basicos a la Banca!"
                              : "No habia basicos en mazo",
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
  ctx.boton_usar.set_visible(false);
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
  int idx_otro_objeto = -1;
  for (int m = 0; m < ctx.jugador.mano.size(); ++m) {
    if (m != ctx.indice_mano) {
      const InfoCarta &m_info = obtener_info_carta(ctx.jugador.mano[m]);
      if (m_info.tipo1 == NO_POKEMON && m_info.tipo2 == OBJETO) {
        idx_otro_objeto = m;
        break;
      }
    }
  }
  if (idx_otro_objeto == -1) {
    mostrar_anuncio("Requiere descartar 1 Objeto", 45);
    return false;
  }
  int primero =
      ctx.indice_mano > idx_otro_objeto ? ctx.indice_mano : idx_otro_objeto;
  int segundo =
      ctx.indice_mano > idx_otro_objeto ? idx_otro_objeto : ctx.indice_mano;
  ctx.jugador.descarte.push_back(quitar_de_mano(ctx.jugador, primero));
  ctx.jugador.descarte.push_back(quitar_de_mano(ctx.jugador, segundo));

  if (ctx.random.get_int(0, 2) == 1 && !ctx.jugador.deck.empty()) {
    robar_cartas(ctx.jugador, ctx.sprite_tope_deck, 1);
    barajear_mazo(ctx.jugador.deck, ctx.random);
    mostrar_anuncio("Cramobot: Cara! +1 carta", 50);
  } else {
    mostrar_anuncio("Cramobot: Cruz! Fallo", 50);
  }
  return true;
}

bool jugar_brillo_de_camila(ContextoCarta &ctx) {
  if (ctx.jugador.contar_golpe_fusion_en_campo() == 0) {
    mostrar_anuncio("Sin Pokemon Golpe Fusion", 45);
    return false;
  }
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);

  int unidas = 0;
  for (int s = 0; s < 6 && unidas < 2; ++s) {
    if (ctx.jugador.campo[s].ocupado() &&
        obtener_info_carta(ctx.jugador.campo[s].id_carta()).es_golpe_fusion()) {
      for (int d = 0; d < ctx.jugador.deck.size(); ++d) {
        if (obtener_info_carta(ctx.jugador.deck[d]).tipo1 == ENERGIAS_BASICA) {
          uint8_t t_e = obtener_info_carta(ctx.jugador.deck[d]).tipo2;
          ctx.jugador.deck.erase(ctx.jugador.deck.begin() + d);
          ctx.jugador.unir_energia_a_slot(s, t_e);
          ++unidas;
          break;
        }
      }
    }
  }
  barajear_mazo(ctx.jugador.deck, ctx.random);
  mostrar_anuncio(unidas > 0 ? "Brillo de Camila: +Energia!"
                             : "Sin energias en el mazo",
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
    ctx.boton_usar.set_visible(false);
    slot_banca_j = elegir_objetivo_campo(ctx.jugador, ctx.oponente, ctx.flecha,
                                         DE_JUEGO_J, true);
    if (slot_banca_j <= 0) {
      return false;
    }
  }
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  for (int s = 1; s < 6; ++s) {
    if (ctx.oponente.campo[s].ocupado()) {
      intercambiar_slots_campo(ctx.oponente, 0, s);
      break;
    }
  }
  if (slot_banca_j > 0) {
    intercambiar_slots_campo(ctx.jugador, 0, slot_banca_j);
  }
  mostrar_anuncio("Cuerda Huida activada!", 45);
  return true;
}

bool jugar_cristal_niebla(ContextoCarta &ctx) {
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  int idx_encontrado = -1;
  for (int d = 0; d < ctx.jugador.deck.size(); ++d) {
    const InfoCarta &c_info = obtener_info_carta(ctx.jugador.deck[d]);
    if (c_info.tipo2 == PSIQUICO &&
        (c_info.es_basico() || c_info.tipo1 == ENERGIAS_BASICA)) {
      idx_encontrado = d;
      break;
    }
  }
  if (idx_encontrado != -1) {
    IdCarta encontrada = ctx.jugador.deck[idx_encontrado];
    ctx.jugador.deck.erase(ctx.jugador.deck.begin() + idx_encontrado);
    agregar_a_mano(ctx.jugador, encontrada);
    barajear_mazo(ctx.jugador.deck, ctx.random);
    mostrar_anuncio("Cristal Niebla: Carta a mano!", 50);
  } else {
    barajear_mazo(ctx.jugador.deck, ctx.random);
    mostrar_anuncio("No se encontro carta Psiquica", 45);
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
  ctx.boton_usar.set_visible(false);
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
    mostrar_anuncio("Necesitas 2 cartas mas!", 45);
    return false;
  }
  IdCarta id = quitar_de_mano(ctx.jugador, ctx.indice_mano);
  ctx.jugador.descarte.push_back(id);
  for (int k = 0; k < 2; ++k) {
    IdCarta desc = quitar_de_mano(ctx.jugador, ctx.jugador.mano.size() - 1);
    ctx.jugador.descarte.push_back(desc);
  }
  bool tiene_mew_v = false;
  for (int s = 0; s < 6; ++s) {
    if (ctx.jugador.campo[s].id_carta() == MEW_V) {
      tiene_mew_v = true;
    }
  }
  int idx_poke = -1;
  for (int d = 0; d < ctx.jugador.deck.size(); ++d) {
    if (obtener_info_carta(ctx.jugador.deck[d]).es_pokemon()) {
      idx_poke = d;
      if (tiene_mew_v && ctx.jugador.deck[d] == MEW_VMAX) {
        break;
      }
      if (!tiene_mew_v &&
          (ctx.jugador.deck[d] == MEW_V || ctx.jugador.deck[d] == GENESECT_V)) {
        break;
      }
    }
  }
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
       nullptr}},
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
       50,
       "Gotas Brillantes",
       false,
       false,
       nullptr,
       nullptr,
       nullptr},
      {0, {0, 0, 0, 0, 0}, 0, "", false, false, nullptr, nullptr, nullptr}},
     &bn::sprite_items::oricorio,
     -1,
     50,
     "HAB: Lección de Fervor\n"
     "Los ataques de los Pokémon de tu rival hacen 20 puntos de daño menos a todos tus Pokémon Golpe Fusión. No puedes aplicar más de 1 habilidad Lección de Fervor a la vez.\n"
     "---\n"
     "    Gotas Brillantes  50\n"
     "Pon 5 contadores de daño en el Pokémon Activo de tu rival."},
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
     "Energía Psíquica Básica"}};

} // namespace

const InfoCarta &obtener_info_carta(IdCarta id) {
  if (id >= TOTAL_CARTAS) {
    return TABLA_CARTAS[CARTA_NINGUNA];
  }
  return TABLA_CARTAS[id];
}
