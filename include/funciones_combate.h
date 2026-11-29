#ifndef FUNCIONES_COMBATE_H
#define FUNCIONES_COMBATE_H

#include "bn_array.h"
#include "bn_fixed_point.h"
#include "bn_optional.h"
#include "bn_random.h"
#include "bn_sprite_ptr.h"
#include "bn_string_view.h"
#include "bn_vector.h"

#include "enumeraciones.h"
#include "estatus.h"

struct InfoCarta;
using FnFiltroSlot = bool (*)(const SlotPokemon &slot);
using FnFiltroCarta = bool (*)(const InfoCarta &info);

// Tiempo de espera (en frames a 60 FPS) entre cada accion del bot (60 = 1 seg)
inline constexpr int DELAY_ACCION_BOT_FRAMES = 60;

// Estado de un jugador en RAM (~350 bytes en lugar de 3,000+ bytes)
struct EstadoJugador {
  uint8_t quien;
  bn::vector<IdCarta, 60> deck;
  bn::vector<IdCarta, 60> mano;
  bn::vector<bn::sprite_ptr, 60> mano_sprites;
  bn::vector<IdCarta, 60> descarte;
  bn::optional<bn::sprite_ptr> sprite_descarte;
  bn::vector<IdCarta, 6> premios;
  bn::array<SlotPokemon, 6> campo; // [0] = Activo, [1..5] = Banca

  // Flags por turno
  bool energia_unida_este_turno = false;
  bool partidario_usado_este_turno = false;
  bool retirada_usada_este_turno = false;
  uint8_t caramelos_energeticos_turno = 0;

  int cantidad_en_campo() const;
  int primer_slot_libre_banca() const;
  int contar_golpe_fusion_en_campo() const;
  int contar_energias_en_campo() const;
  int contar_energias_golpe_fusion_en_campo() const;
  void unir_energia_a_slot(int slot, uint8_t tipo_energia);
  void descartar_energias_golpe_fusion_invalidas();
  void refrescar_sprite_descarte();
  void iniciar_nuevo_turno();
};

void barajear_mazo(bn::vector<IdCarta, 60> &deck, bn::random &random);
int16_t
calcular_danho_ataque(const EstadoJugador &atacante, int slot_atacante_idx,
                      const EstadoJugador &defensor, int slot_defensor_idx,
                      IdCarta carta_que_define_ataque, int indice_ataque);

// Primitivas reutilizables del tablero para los efectos de cartas
void mostrar_anuncio(bn::string_view mensaje, int frames = 55);
bool lanzar_moneda(bn::random &random);
void robar_cartas(EstadoJugador &jug, bn::sprite_ptr &sprite_tope_deck,
                  int cantidad);
void agregar_a_mano(EstadoJugador &jug, IdCarta id);
IdCarta quitar_de_mano(EstadoJugador &jug, int indice);
void intercambiar_slots_campo(EstadoJugador &jug, int slot_a, int slot_b);
void colocar_basico_en_campo(EstadoJugador &jug, int slot, IdCarta id);
int seleccionar_slot_campo(EstadoJugador &j_hum, EstadoJugador &j_opo,
                           bn::sprite_ptr &flecha, int condicion,
                           bool solo_banca = false,
                           FnFiltroSlot filtro = nullptr,
                           bool permitir_cancelar = true,
                           int slot_excluido = -1,
                           bn::string_view titulo = "");
int elegir_objetivo_campo(EstadoJugador &quien_decide, EstadoJugador &objetivo,
                          bn::sprite_ptr &flecha, int condicion,
                          bool solo_banca = false,
                          FnFiltroSlot filtro = nullptr,
                          bool permitir_cancelar = true,
                          int slot_excluido = -1,
                          bn::string_view titulo = "");
int elegir_carta_deck(EstadoJugador &quien_decide, EstadoJugador &otro,
                      bn::sprite_ptr &flecha, FnFiltroCarta filtro = nullptr,
                      bn::string_view titulo = "Elige carta del mazo",
                      bool permitir_cancelar = true);
int elegir_carta_mano(EstadoJugador &quien_decide, EstadoJugador &otro,
                      bn::sprite_ptr &flecha, int indice_excluido_1 = -1,
                      int indice_excluido_2 = -1,
                      FnFiltroCarta filtro = nullptr,
                      bn::string_view titulo = "Elige carta de tu mano");
int elegir_ataque_pokemon(const SlotPokemon &slot, IdCarta id_carta_origen,
                          bn::sprite_ptr &flecha, bool verificar_energia);
int elegir_opcion_menu_derecha(const char *const *etiquetas, int num_opciones,
                               bn::sprite_ptr &flecha);
bool confirmar_accion(bn::string_view pregunta);
void debilitar_slot(EstadoJugador &defensor, int slot_idx,
                    EstadoJugador &atacante, bn::sprite_ptr *flecha = nullptr);

bool combate(const bn::vector<IdCarta, 60> &mazo_inicial_j,
             const bn::vector<IdCarta, 60> &mazo_inicial_o, bn::random &random);

#endif // FUNCIONES_COMBATE_H
