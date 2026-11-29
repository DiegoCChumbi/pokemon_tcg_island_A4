#ifndef ESTATUS_H
#define ESTATUS_H

#include "bn_fixed_point.h"
#include "bn_optional.h"
#include "bn_sprite_ptr.h"
#include "bn_vector.h"
#include "enumeraciones.h"

// Representa un slot en el campo de batalla (Activo = 0, Banca = 1..5)
class SlotPokemon {
private:
  IdCarta carta_actual = CARTA_NINGUNA;
  IdCarta preevolucion_debajo = CARTA_NINGUNA;
  IdCarta herramienta = CARTA_NINGUNA;
  int16_t danho_acumulado = 0;
  uint8_t condicion_especial = NINGUNO;
  bool jugado_este_turno = false;
  bool habilidad_usada_este_turno = false;
  uint8_t turnos_bloqueado_atacar = 0;

  bn::optional<bn::sprite_ptr> sprite_pokemon;
  bn::vector<uint8_t, 10> energias_atachadas;
  bn::vector<bn::sprite_ptr, 12> energias_sprites;

  void refrescar_sprites_energias(bn::fixed_point pos);

public:
  SlotPokemon() = default;

  bool ocupado() const { return carta_actual != CARTA_NINGUNA; }
  IdCarta id_carta() const { return carta_actual; }
  IdCarta id_preevolucion() const { return preevolucion_debajo; }
  IdCarta id_herramienta() const { return herramienta; }
  int16_t obtener_danho() const { return danho_acumulado; }
  int16_t obtener_ps_restantes() const;
  int16_t obtener_ps_maximos() const;
  uint8_t obtener_condicion_especial() const { return condicion_especial; }
  bool es_recien_jugado() const { return jugado_este_turno; }
  bool uso_habilidad() const { return habilidad_usada_este_turno; }
  bool bloqueado_atacar() const { return turnos_bloqueado_atacar > 0; }
  const bn::vector<uint8_t, 10> &obtener_energias() const {
    return energias_atachadas;
  }
  bool tiene_energia_golpe_fusion() const;
  int contar_energias_golpe_fusion() const;

  void colocar_basico(IdCarta id, bn::fixed_point pos);
  void evolucionar(IdCarta id_evo, bn::fixed_point pos);
  void unir_herramienta(IdCarta id_tool) { herramienta = id_tool; }
  void recibir_danho(int16_t cantidad);
  void curar_danho(int16_t cantidad);
  void establecer_condicion_especial(uint8_t cond) {
    condicion_especial = cond;
  }
  void marcar_nuevo_turno();
  void marcar_habilidad_usada(bool usada) {
    habilidad_usada_este_turno = usada;
  }
  void marcar_no_puede_atacar(bool bloq) {
    turnos_bloqueado_atacar = bloq ? 2 : 0;
  }

  void agrega_mini_energia(uint8_t tipo, bn::fixed_point pos);
  void eliminar_energia(uint8_t tipo, bn::fixed_point pos);
  void eliminar_una_energia(bn::fixed_point pos);
  void actualizar_posicion_visual(bn::fixed_point pos);
  void ocultar_sprites(bool ocultar);
  void liberar_sprites();
  void reconstruir_sprites(bn::fixed_point pos);
  void animar_ko();
  void limpiar();

  // Verifica si las energias unidas cubren el costo del ataque indicado (0 o 1)
  bool puede_pagar_ataque(int indice_ataque) const;
};

#endif // ESTATUS_H
