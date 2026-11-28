#include "estatus.h"
#include "base_datos_cartas.h"
#include "funciones_cartas.h"
#include "funciones_mini_energias.h"

int16_t SlotPokemon::obtener_ps_maximos() const {
    if(!ocupado()) {
        return 0;
    }
    return int16_t(obtener_info_carta(carta_actual).ps);
}

int16_t SlotPokemon::obtener_ps_restantes() const {
    if(!ocupado()) {
        return 0;
    }
    int16_t restantes = obtener_ps_maximos() - danho_acumulado;
    return restantes > 0 ? restantes : 0;
}

void SlotPokemon::colocar_basico(IdCarta id, bn::fixed_point pos) {
    limpiar();
    carta_actual = id;
    jugado_este_turno = true;
    sprite_pokemon = crear_sprite_carta(id, pos.x(), pos.y(), false);
}

void SlotPokemon::evolucionar(IdCarta id_evo, bn::fixed_point pos) {
    preevolucion_debajo = carta_actual;
    carta_actual = id_evo;
    condicion_especial = NINGUNO;
    jugado_este_turno = true;
    habilidad_usada_este_turno = false;
    no_puede_atacar_este_turno = false;
    sprite_pokemon = crear_sprite_carta(id_evo, pos.x(), pos.y(), false);
    actualizar_posicion_visual(pos);
}

void SlotPokemon::recibir_danho(int16_t cantidad) {
    if(cantidad > 0) {
        danho_acumulado += cantidad;
    }
}

void SlotPokemon::curar_danho(int16_t cantidad) {
    danho_acumulado -= cantidad;
    if(danho_acumulado < 0) {
        danho_acumulado = 0;
    }
}

void SlotPokemon::marcar_nuevo_turno() {
    jugado_este_turno = false;
    habilidad_usada_este_turno = false;
    no_puede_atacar_este_turno = false;
}

void SlotPokemon::agrega_mini_energia(uint8_t tipo, bn::fixed_point pos) {
    if(energias_atachadas.full()) {
        return;
    }
    int n = energias_atachadas.size();
    energias_atachadas.push_back(tipo);
    dibuja_mini_energia(tipo, pos.x() - 7 + n * 4, pos.y() + 10, energias_sprites);
}

void SlotPokemon::actualizar_posicion_visual(bn::fixed_point pos) {
    if(sprite_pokemon.has_value()) {
        sprite_pokemon->set_position(pos);
    }
    int n = 0;
    for(bn::sprite_ptr& temp : energias_sprites) {
        temp.set_x(pos.x() - 7 + n * 4);
        temp.set_y(pos.y() + 10);
        ++n;
    }
}

void SlotPokemon::eliminar_energia(uint8_t tipo, bn::fixed_point pos) {
    auto ite_sprite = energias_sprites.begin();
    for(auto ite = energias_atachadas.begin(); ite != energias_atachadas.end(); ++ite) {
        if(*ite == tipo) {
            energias_atachadas.erase(ite);
            energias_sprites.erase(ite_sprite);
            break;
        }
        ++ite_sprite;
    }
    actualizar_posicion_visual(pos);
}

void SlotPokemon::eliminar_una_energia(bn::fixed_point pos) {
    if(!energias_atachadas.empty()) {
        energias_atachadas.pop_back();
        energias_sprites.pop_back();
        actualizar_posicion_visual(pos);
    }
}

void SlotPokemon::ocultar_sprites(bool ocultar) {
    if(sprite_pokemon.has_value()) {
        sprite_pokemon->set_visible(!ocultar);
    }
    for(bn::sprite_ptr& s : energias_sprites) {
        s.set_visible(!ocultar);
    }
}

void SlotPokemon::liberar_sprites() {
    sprite_pokemon.reset();
    energias_sprites.clear();
}

void SlotPokemon::reconstruir_sprites(bn::fixed_point pos) {
    liberar_sprites();
    if(!ocupado()) {
        return;
    }
    sprite_pokemon = crear_sprite_carta(carta_actual, pos.x(), pos.y(), false);
    int n = 0;
    for(uint8_t tipo : energias_atachadas) {
        dibuja_mini_energia(tipo, pos.x() - 7 + n * 4, pos.y() + 10, energias_sprites);
        ++n;
    }
}

void SlotPokemon::limpiar() {
    carta_actual = CARTA_NINGUNA;
    preevolucion_debajo = CARTA_NINGUNA;
    herramienta = CARTA_NINGUNA;
    danho_acumulado = 0;
    condicion_especial = NINGUNO;
    jugado_este_turno = false;
    habilidad_usada_este_turno = false;
    no_puede_atacar_este_turno = false;
    sprite_pokemon.reset();
    energias_atachadas.clear();
    energias_sprites.clear();
}

bool SlotPokemon::puede_pagar_ataque(int indice_ataque) const {
    if(!ocupado()) {
        return false;
    }
    const InfoCarta& info = obtener_info_carta(carta_actual);
    if(indice_ataque < 0 || indice_ataque >= info.num_ataques) {
        return false;
    }
    const CostoAtaque& costo = info.ataques[indice_ataque];
    if(energias_atachadas.size() < costo.num_energias) {
        return false;
    }

    // Copiamos el conteo pequeno de energias (max 10 bytes en stack)
    bool usadas[10] = { false };
    int incoloras_requeridas = 0;

    // 1. Verificar energias de color especifico
    for(int i = 0; i < costo.num_energias; ++i) {
        uint8_t req = costo.tipos[i];
        if(req == NORMAL || req == GRATIS) {
            if(req == NORMAL) {
                ++incoloras_requeridas;
            }
            continue;
        }
        bool encontrada = false;
        for(int j = 0; j < energias_atachadas.size(); ++j) {
            if(!usadas[j] && energias_atachadas[j] == req) {
                usadas[j] = true;
                encontrada = true;
                break;
            }
        }
        if(!encontrada) {
            return false;
        }
    }

    // 2. Verificar energias incoloras (cualquier energia restante sirve)
    int disponibles = 0;
    for(int j = 0; j < energias_atachadas.size(); ++j) {
        if(!usadas[j]) {
            ++disponibles;
        }
    }

    return disponibles >= incoloras_requeridas;
}
