#ifndef BASE_DATOS_CARTAS_H
#define BASE_DATOS_CARTAS_H

#include "bn_common.h"
#include "bn_optional.h"
#include "bn_sprite_item.h"
#include "enumeraciones.h"

struct EstadoJugador;
namespace bn {
class random;
class sprite_ptr;
} // namespace bn

// Contexto compartido durante el calculo de dano de un ataque
struct ContextoAtaque {
  const EstadoJugador &atacante;
  const EstadoJugador &defensor;
  int slot_atacante;
  int slot_defensor;
  int16_t danho;
  bool ignora_efectos_defensor;
};

// Contexto compartido al jugar cartas de Entrenador o activar habilidades
struct ContextoCarta {
  EstadoJugador &jugador;
  EstadoJugador &oponente;
  int indice_mano;
  bn::sprite_ptr &flecha;
  bn::optional<bn::sprite_ptr> &boton_usar;
  bn::sprite_ptr &sprite_tope_deck;
  int n_turno;
  bn::random &random;
};

struct AtaqueResuelto {
  IdCarta carta_origen;
  int indice_ataque;
};

using FnCalcularDanho = void (*)(ContextoAtaque &ctx);
using FnModificadorPasivo = void (*)(ContextoAtaque &ctx);
using FnEfectoPostAtaque = void (*)(EstadoJugador &atacante,
                                    EstadoJugador &defensor, int slot_atacante,
                                    bn::sprite_ptr &flecha,
                                    bn::random &random);
using FnResolverAtaque = AtaqueResuelto (*)(EstadoJugador &atacante,
                                            EstadoJugador &defensor,
                                            IdCarta carta_actual,
                                            int indice_actual,
                                            bn::sprite_ptr &flecha);
using FnJugarCarta = bool (*)(ContextoCarta &ctx);
using FnHabilidadActiva = bool (*)(ContextoCarta &ctx, int slot_origen);
using FnAlUnirEnergia = void (*)(EstadoJugador &jug, int slot_objetivo);

struct CostoAtaque {
  uint8_t num_energias;
  uint8_t tipos[5]; // Cada elemento es un Tipo2 (ej. PSIQUICO, METAL,
                    // NORMAL=Incolora)
  uint16_t danho_base;
  const char *nombre_ataque;
  bool ignora_efectos_defensor;
  bool bloquea_proximo_turno;
  FnResolverAtaque on_resolver_ataque;
  FnCalcularDanho on_calcular_danho;
  FnEfectoPostAtaque on_post_ataque;
};

struct InfoCarta {
  IdCarta id;
  const char *nombre;
  uint8_t tipo1; // Tipo1: NORMAL_C, V, VMAX, NO_POKEMON, ENERGIAS_BASICA...
  uint8_t tipo2; // Tipo2 (si es Pokemon/Energia) o Tipo2_no_pokemon (si es
                 // NO_POKEMON)
  uint8_t stage; // 0 = Basico, 1 = Fase 1 / VMAX / VSTAR, 2 = Fase 2
  uint16_t ps;   // Puntos de salud (0 si no es Pokemon)
  bool tiene_habilidad;
  IdCarta preevolucion;        // CARTA_NINGUNA si es basico
  uint8_t arquetipo;           // Arquetipo (ARQ_GOLPE_FUSION, etc.)
  uint8_t debilidad;           // Tipo2 (0 = ninguna)
  uint8_t resistencia;         // Tipo2 (0 = ninguna)
  uint8_t retirada;            // Costo de retirada (0..5)
  uint8_t premios_al_caer;     // 1 para normales, 2 para V, 3 para VMAX
  bool pasiva_unica_por_campo; // Si true, la pasiva solo aplica 1 vez aunque
                               // haya varias copias en mesa
  bool es_herramienta; // True para Herramientas Pokemon (Cinturon Eleccion,
                       // etc.)
  FnModificadorPasivo
      on_modificar_ataque_propio; // Ej. Herramientas del atacante
  FnModificadorPasivo
      on_modificar_danho_recibido; // Ej. Habilidades defensivas (Oricorio)
  FnJugarCarta on_jugar;           // Ej. Objetos y Partidarios
  FnHabilidadActiva on_habilidad_activa; // Ej. Genesect V
  FnAlUnirEnergia on_al_unir_energia;    // Ej. Estadio Viejo Cementerio
  uint8_t num_ataques;
  CostoAtaque ataques[2];
  const bn::sprite_item *arte_full;
  int8_t offset_x_arte;
  int8_t offset_y_arte;
  const char *texto;

  constexpr bool es_pokemon() const {
    return tipo1 >= NORMAL_C && tipo1 <= VMAX_H;
  }

  constexpr bool es_basico() const { return es_pokemon() && stage == 0; }

  constexpr bool es_v_o_vmax() const { return tipo1 >= V && tipo1 <= VMAX_H; }

  constexpr bool es_golpe_fusion() const {
    return arquetipo == ARQ_GOLPE_FUSION || arquetipo == ARQ_GOLPE_TODOS;
  }
};

// Acceso en O(1) directo desde la ROM (0 bytes de RAM)
const InfoCarta &obtener_info_carta(IdCarta id);

#endif // BASE_DATOS_CARTAS_H
