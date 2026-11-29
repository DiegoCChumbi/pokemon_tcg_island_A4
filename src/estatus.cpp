#include "estatus.h"
#include "base_datos_cartas.h"
#include "funciones_cartas.h"
#include "funciones_mini_energias.h"

#include "bn_core.h"
#include "bn_sprite_double_size_mode.h"
#include "bn_sprite_text_generator.h"
#include "bn_string.h"
#include "fuente_compacta.h"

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
    turnos_bloqueado_atacar = 0;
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
    if(turnos_bloqueado_atacar > 0) {
        --turnos_bloqueado_atacar;
    }
}

void SlotPokemon::refrescar_sprites_energias(bn::fixed_point pos) {
    energias_sprites.clear();
    int total = energias_atachadas.size();
    if(total == 0) {
        return;
    }
    if(total <= 4) {
        for(int n = 0; n < total; ++n) {
            dibuja_mini_energia(energias_atachadas[n], pos.x() - 7 + n * 4, pos.y() + 10, energias_sprites);
        }
        return;
    }

    // Mas de 4 energias: agrupar por cada tipo distinto presente
    uint8_t conteo[12] = { 0 };
    uint8_t orden_tipos[12];
    int num_tipos = 0;
    for(uint8_t t : energias_atachadas) {
        uint8_t idx = (t < 12) ? t : 1;
        if(conteo[idx] == 0) {
            orden_tipos[num_tipos++] = idx;
        }
        ++conteo[idx];
    }

    bn::sprite_text_generator text_gen(fuente_compacta_sprite_font);
    text_gen.set_left_alignment();

    int x_cur = pos.x().integer() - 8;
    int y_cur = pos.y().integer() + 10;
    for(int i = 0; i < num_tipos; ++i) {
        uint8_t t = orden_tipos[i];
        int cant = conteo[t];
        dibuja_mini_energia(t, x_cur, y_cur, energias_sprites);
        x_cur += 5;
        if(cant > 1 && energias_sprites.size() + 2 <= energias_sprites.max_size()) {
            text_gen.generate(x_cur, y_cur, bn::to_string<8>(cant), energias_sprites);
            x_cur += (cant >= 10) ? 10 : 6;
        }
    }
}

void SlotPokemon::agrega_mini_energia(uint8_t tipo, bn::fixed_point pos) {
    if(energias_atachadas.full()) {
        return;
    }
    energias_atachadas.push_back(tipo);
    refrescar_sprites_energias(pos);
}

void SlotPokemon::actualizar_posicion_visual(bn::fixed_point pos) {
    if(sprite_pokemon.has_value()) {
        sprite_pokemon->set_position(pos);
    }
    refrescar_sprites_energias(pos);
}

void SlotPokemon::eliminar_energia(uint8_t tipo, bn::fixed_point pos) {
    for(auto ite = energias_atachadas.begin(); ite != energias_atachadas.end(); ++ite) {
        if(*ite == tipo) {
            energias_atachadas.erase(ite);
            break;
        }
    }
    refrescar_sprites_energias(pos);
}

void SlotPokemon::eliminar_una_energia(bn::fixed_point pos) {
    if(!energias_atachadas.empty()) {
        energias_atachadas.pop_back();
        refrescar_sprites_energias(pos);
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
    refrescar_sprites_energias(pos);
}

void SlotPokemon::animar_ko() {
    if(!sprite_pokemon.has_value()) {
        return;
    }
    sprite_pokemon->set_double_size_mode(bn::sprite_double_size_mode::ENABLED);
    for(int a = 2; a <= 20; a += 2) {
        sprite_pokemon->set_rotation_angle(a);
        bn::core::update();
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
    turnos_bloqueado_atacar = 0;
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
        // Energía Golpe Fusión proporciona cualquier tipo (1 a la vez)
        if(!encontrada) {
            for(int j = 0; j < energias_atachadas.size(); ++j) {
                if(!usadas[j] && energias_atachadas[j] == GOLPE_FUSION) {
                    usadas[j] = true;
                    encontrada = true;
                    break;
                }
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

bool SlotPokemon::tiene_energia_golpe_fusion() const {
    for(uint8_t t : energias_atachadas) {
        if(t == GOLPE_FUSION) {
            return true;
        }
    }
    return false;
}

int SlotPokemon::contar_energias_golpe_fusion() const {
    int count = 0;
    for(uint8_t t : energias_atachadas) {
        if(t == GOLPE_FUSION) {
            ++count;
        }
    }
    return count;
}
