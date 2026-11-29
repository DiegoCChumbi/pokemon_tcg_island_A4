#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_random.h"
#include "bn_regular_bg_items_playmat.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_vector.h"
#include "fuente_compacta.h"

#include "escena_mapa.h"
#include "progreso_jugador.h"

namespace {

// Devuelve true si el jugador pulsó SELECT para reiniciar su partida en SRAM
bool esperar_inicio_con_entropia(bn::random &random) {
  bn::regular_bg_ptr fondo = bn::regular_bg_items::playmat.create_bg(0, 0);
  bn::sprite_text_generator text(fuente_compacta_sprite_font);
  text.set_center_alignment();

  bn::vector<bn::sprite_ptr, 32> sprites;
  text.generate(30, -18, "POKEMON TCG ISLAND", sprites);
  text.generate(30, 4, "A / START: Continuar", sprites);
  text.generate(30, 18, "SELECT: Nueva Partida", sprites);

  bool nueva_partida = false;
  while (true) {
    if (bn::keypad::a_pressed() || bn::keypad::start_pressed()) {
      break;
    }
    if (bn::keypad::select_pressed()) {
      nueva_partida = true;
      break;
    }
    random.update();
    bn::core::update();
  }
  while (bn::keypad::a_held() || bn::keypad::start_held() ||
         bn::keypad::select_held()) {
    random.update();
    bn::core::update();
  }
  return nueva_partida;
}

} // namespace

int main() {
  bn::core::init();
  bn::random random;

  ProgresoJugador progreso;
  bool reiniciar = esperar_inicio_con_entropia(random);
  if (reiniciar) {
    progreso.inicializar_nuevo();
    progreso.guardar_sram();
  } else {
    progreso.cargar_o_inicializar_sram();
  }

  ejecutar_escena_mapa(progreso, random);
}
