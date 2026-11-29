#ifndef PROGRESO_JUGADOR_H
#define PROGRESO_JUGADOR_H

#include "bn_common.h"
#include "bn_vector.h"
#include "enumeraciones.h"

inline constexpr int MAX_MAZOS_GUARDADOS = 4;
inline constexpr uint32_t PRECIO_SOBRE_GOLPE_FUSION = 200;
inline constexpr uint32_t RECOMPENSA_VICTORIA_NPC = 300;
inline constexpr uint8_t CARTAS_POR_SOBRE_DEFAULT = 5;

struct MazoGuardado {
  char nombre[16];
  uint8_t copias[TOTAL_CARTAS];
  bool ocupado;

  void limpiar(const char *nuevo_nombre = "Mazo Vacio");
  int total_cartas() const;
  int contar_basicos() const;
  bool es_valido_para_jugar() const;
  bn::vector<IdCarta, 60> construir_vector() const;
};

struct ProgresoJugador {
  uint32_t magic;
  uint32_t pokedolares;
  uint16_t victorias;
  uint8_t mazo_activo;
  uint8_t cartas_por_sobre;
  uint8_t inventario_cartas[TOTAL_CARTAS];
  MazoGuardado mazos[MAX_MAZOS_GUARDADOS];

  void inicializar_nuevo();
  void cargar_o_inicializar_sram();
  void guardar_sram() const;
};

// Construye los mazos de los NPCs del mapa
bn::vector<IdCarta, 60> construir_deck_npc_novato();
bn::vector<IdCarta, 60> construir_deck_npc_campeon();

#endif // PROGRESO_JUGADOR_H
