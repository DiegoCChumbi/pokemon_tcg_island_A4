#include "progreso_jugador.h"
#include "base_datos_cartas.h"

#include "bn_cstring.h"
#include "bn_sram.h"

namespace {

constexpr uint32_t SRAM_MAGIC = 0x50544332; // "PTC2"

void copiar_texto_fijo(char *destino, const char *origen, int tam_max) {
  int i = 0;
  while (i < tam_max - 1 && origen[i] != '\0') {
    destino[i] = origen[i];
    ++i;
  }
  while (i < tam_max) {
    destino[i] = '\0';
    ++i;
  }
}

void agregar_copias_vec(bn::vector<IdCarta, 60> &deck, IdCarta id,
                        int cantidad) {
  for (int i = 0; i < cantidad && !deck.full(); ++i) {
    deck.push_back(id);
  }
}

} // namespace

void MazoGuardado::limpiar(const char *nuevo_nombre) {
  copiar_texto_fijo(nombre, nuevo_nombre, 16);
  for (int i = 0; i < TOTAL_CARTAS; ++i) {
    copias[i] = 0;
  }
  ocupado = false;
}

int MazoGuardado::total_cartas() const {
  int total = 0;
  for (int i = 1; i < TOTAL_CARTAS; ++i) {
    total += copias[i];
  }
  return total;
}

int MazoGuardado::contar_basicos() const {
  int total = 0;
  for (int i = 1; i < TOTAL_CARTAS; ++i) {
    if (copias[i] > 0 && obtener_info_carta(IdCarta(i)).es_basico()) {
      total += copias[i];
    }
  }
  return total;
}

bool MazoGuardado::es_valido_para_jugar() const {
  return total_cartas() == 60 && contar_basicos() > 0;
}

bn::vector<IdCarta, 60> MazoGuardado::construir_vector() const {
  bn::vector<IdCarta, 60> res;
  for (int i = 1; i < TOTAL_CARTAS; ++i) {
    for (int c = 0; c < copias[i] && !res.full(); ++c) {
      res.push_back(IdCarta(i));
    }
  }
  return res;
}

void ProgresoJugador::inicializar_nuevo() {
  magic = SRAM_MAGIC;
  pokedolares = 0;
  victorias = 0;
  mazo_activo = 0;
  cartas_por_sobre = CARTAS_POR_SOBRE_DEFAULT;

  for (int i = 0; i < TOTAL_CARTAS; ++i) {
    inventario_cartas[i] = 0;
  }
  for (int m = 0; m < MAX_MAZOS_GUARDADOS; ++m) {
    mazos[m].limpiar();
  }
  copiar_texto_fijo(mazos[0].nombre, "Fusion Inicial", 16);
  copiar_texto_fijo(mazos[1].nombre, "Mazo 2", 16);
  copiar_texto_fijo(mazos[2].nombre, "Mazo 3", 16);
  copiar_texto_fijo(mazos[3].nombre, "Mazo 4", 16);

  // Versión primitiva del mazo Golpe Fusión (60 cartas exactas)
  auto dar_inicial = [&](IdCarta id, uint8_t cant) {
    inventario_cartas[id] = cant;
    mazos[0].copias[id] = cant;
  };

  // Pokémon (12): sin Mew VMAX aún, pocos V
  dar_inicial(MELOETTA, 4);
  dar_inicial(DEOXYS, 4);
  dar_inicial(ORICORIO, 2);
  dar_inicial(MEW_V, 1);
  dar_inicial(GENESECT_V, 1);

  // Entrenadores (32)
  dar_inicial(CAMBIO, 4);
  dar_inicial(CUERDA_HUIDA, 3);
  dar_inicial(CRISTAL_NIEBLA, 4);
  dar_inicial(ULTRA_BALL, 4);
  dar_inicial(CARAMELO_ENERGETICO, 4);
  dar_inicial(VIEJO_CEMENTERIO, 3);
  dar_inicial(CRAMOBOT, 3);
  dar_inicial(CINTURON_ELECCION, 2);
  dar_inicial(BRILLO_DE_CAMILA, 2);
  dar_inicial(ORDENES_DE_JEFES, 2);
  dar_inicial(PASE_COMBATE_VIP, 1);

  // Energías (16) -> 12 + 32 + 16 = 60 cartas
  dar_inicial(ENERGIA_PSIQUICA, 14);
  dar_inicial(ENERGIA_GOLPE_FUSION, 2);

  mazos[0].ocupado = true;
}

void ProgresoJugador::cargar_o_inicializar_sram() {
  bn::sram::read(*this);
  if (magic != SRAM_MAGIC || mazo_activo >= MAX_MAZOS_GUARDADOS ||
      !mazos[mazo_activo].es_valido_para_jugar()) {
    inicializar_nuevo();
    guardar_sram();
  }
  if (cartas_por_sobre == 0 || cartas_por_sobre > 10) {
    cartas_por_sobre = CARTAS_POR_SOBRE_DEFAULT;
  }
}

void ProgresoJugador::guardar_sram() const { bn::sram::write(*this); }

bn::vector<IdCarta, 60> construir_deck_npc_novato() {
  bn::vector<IdCarta, 60> deck;
  // Mazo accesible de Meloetta / Deoxys / Oricorio (sin VMAX)
  agregar_copias_vec(deck, MELOETTA, 4);
  agregar_copias_vec(deck, DEOXYS, 4);
  agregar_copias_vec(deck, ORICORIO, 3);
  agregar_copias_vec(deck, MEW_V, 1);

  agregar_copias_vec(deck, CAMBIO, 4);
  agregar_copias_vec(deck, CUERDA_HUIDA, 2);
  agregar_copias_vec(deck, CRISTAL_NIEBLA, 4);
  agregar_copias_vec(deck, ULTRA_BALL, 4);
  agregar_copias_vec(deck, CARAMELO_ENERGETICO, 4);
  agregar_copias_vec(deck, VIEJO_CEMENTERIO, 3);
  agregar_copias_vec(deck, CRAMOBOT, 2);
  agregar_copias_vec(deck, CINTURON_ELECCION, 2);
  agregar_copias_vec(deck, BRILLO_DE_CAMILA, 3);
  agregar_copias_vec(deck, ORDENES_DE_JEFES, 2);
  agregar_copias_vec(deck, PASE_COMBATE_VIP, 2);

  agregar_copias_vec(deck, ENERGIA_PSIQUICA, 14);
  agregar_copias_vec(deck, ENERGIA_GOLPE_FUSION, 2);
  return deck;
}

bn::vector<IdCarta, 60> construir_deck_npc_campeon() {
  bn::vector<IdCarta, 60> deck;
  // Mazo competitivo completo Mew VMAX Golpe Fusión
  agregar_copias_vec(deck, MEW_V, 2);
  agregar_copias_vec(deck, MEW_VMAX, 2);
  agregar_copias_vec(deck, GENESECT_V, 2);
  agregar_copias_vec(deck, MELOETTA, 3);
  agregar_copias_vec(deck, DEOXYS, 2);
  agregar_copias_vec(deck, ORICORIO, 1);

  agregar_copias_vec(deck, PASE_COMBATE_VIP, 4);
  agregar_copias_vec(deck, ORDENES_DE_JEFES, 4);
  agregar_copias_vec(deck, CINTURON_ELECCION, 3);
  agregar_copias_vec(deck, CRAMOBOT, 4);
  agregar_copias_vec(deck, BRILLO_DE_CAMILA, 4);
  agregar_copias_vec(deck, CUERDA_HUIDA, 2);
  agregar_copias_vec(deck, CRISTAL_NIEBLA, 4);
  agregar_copias_vec(deck, VIEJO_CEMENTERIO, 2);
  agregar_copias_vec(deck, CARAMELO_ENERGETICO, 4);
  agregar_copias_vec(deck, CAMBIO, 2);
  agregar_copias_vec(deck, ULTRA_BALL, 4);

  agregar_copias_vec(deck, ENERGIA_PSIQUICA, 7);
  agregar_copias_vec(deck, ENERGIA_GOLPE_FUSION, 4);
  return deck;
}
