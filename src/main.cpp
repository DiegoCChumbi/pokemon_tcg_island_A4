#include "bn_core.h"
#include "bn_random.h"
#include "bn_vector.h"

#include "enumeraciones.h"
#include "funciones_combate.h"

namespace {

void agregar_copias(bn::vector<IdCarta, 60>& deck, IdCarta id, int cantidad) {
    for(int i = 0; i < cantidad && !deck.full(); ++i) {
        deck.push_back(id);
    }
}

bn::vector<IdCarta, 60> construir_deck_mew_fusion() {
    bn::vector<IdCarta, 60> deck;

    // Pokémon (12)
    agregar_copias(deck, MEW_V, 2);
    agregar_copias(deck, MEW_VMAX, 2);
    agregar_copias(deck, GENESECT_V, 2);
    agregar_copias(deck, MELOETTA, 3);
    agregar_copias(deck, DEOXYS, 2);
    agregar_copias(deck, ORICORIO, 1);

    // Entrenadores (37)
    agregar_copias(deck, PASE_COMBATE_VIP, 4);
    agregar_copias(deck, ORDENES_DE_JEFES, 4);
    agregar_copias(deck, CINTURON_ELECCION, 3);
    agregar_copias(deck, CRAMOBOT, 4);
    agregar_copias(deck, BRILLO_DE_CAMILA, 4);
    agregar_copias(deck, CUERDA_HUIDA, 2);
    agregar_copias(deck, CRISTAL_NIEBLA, 4);
    agregar_copias(deck, VIEJO_CEMENTERIO, 2);
    agregar_copias(deck, CARAMELO_ENERGETICO, 4);
    agregar_copias(deck, CAMBIO, 2);
    agregar_copias(deck, ULTRA_BALL, 4);

    // Energías (11) -> Total = 60 cartas (60 bytes en RAM)
    agregar_copias(deck, ENERGIA_PSIQUICA, 11);

    return deck;
}

} // namespace

int main() {
    bn::core::init();
    bn::random random;

    bn::vector<IdCarta, 60> deck1 = construir_deck_mew_fusion();
    bn::vector<IdCarta, 60> deck2 = deck1;

    while(true) {
        combate(deck1, deck2, random);
        bn::core::update();
    }
}
