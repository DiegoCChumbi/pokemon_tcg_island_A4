#ifndef FUNCIONES_COMBATE_H
#define FUNCIONES_COMBATE_H

#include "bn_vector.h"
#include "bn_array.h"
#include "bn_random.h"
#include "bn_fixed_point.h"
#include "bn_sprite_ptr.h"
#include "bn_optional.h"

#include "enumeraciones.h"
#include "estatus.h"

// Estado de un jugador en RAM (~350 bytes en lugar de 3,000+ bytes)
struct EstadoJugador {
    uint8_t quien = JUGADOR;
    bn::vector<IdCarta, 60> deck;
    bn::vector<IdCarta, 60> mano;
    bn::vector<bn::sprite_ptr, 60> mano_sprites;
    bn::vector<IdCarta, 60> descarte;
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
    void unir_energia_a_slot(int slot, uint8_t tipo_energia);
    void iniciar_nuevo_turno();
};

void barajear_mazo(bn::vector<IdCarta, 60>& deck, bn::random& random);

void combate(const bn::vector<IdCarta, 60>& mazo_inicial_j,
             const bn::vector<IdCarta, 60>& mazo_inicial_o,
             bn::random& random);

#endif // FUNCIONES_COMBATE_H
