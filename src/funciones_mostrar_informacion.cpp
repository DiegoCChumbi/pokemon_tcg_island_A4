#include "funciones_mostrar_informacion.h"
#include "base_datos_cartas.h"
#include "funciones_cartas_full.h"
#include "funciones_mini_energias.h"

#include "bn_core.h"
#include "bn_vector.h"
#include "bn_string.h"
#include "bn_sprite_ptr.h"
#include "bn_keypad.h"
#include "bn_sprite_text_generator.h"
#include "common_variable_8x8_sprite_font.h"
#include "bn_blending.h"
#include "bn_affine_bg_ptr.h"
#include "bn_affine_bg_builder.h"
#include "bn_regular_bg_ptr.h"

#include "bn_regular_bg_items_informacion_cartas.h"
#include "bn_affine_bg_items_pantalla_gris.h"

namespace {

bn::vector<bn::sprite_ptr, 10> imprime_energias_costo(const CostoAtaque& ataque, int x, int y) {
    bn::vector<bn::sprite_ptr, 10> imagenes;
    if(ataque.num_energias == 0) {
        dibuja_mini_energia(GRATIS, x, y, imagenes);
        return imagenes;
    }
    for(int i = 0; i < ataque.num_energias; ++i) {
        dibuja_mini_energia(ataque.tipos[i], x, y, imagenes);
        x += 5;
    }
    return imagenes;
}

} // namespace

void mostrar_informacion(IdCarta id) {
    if(id == CARTA_NINGUNA) {
        return;
    }

    const InfoCarta& actual = obtener_info_carta(id);

    bn::regular_bg_ptr informacion = bn::regular_bg_items::informacion_cartas.create_bg(0, 0);

    bn::blending::set_transparency_alpha(0.6);
    bn::affine_bg_builder builder(bn::affine_bg_items::pantalla_gris);
    builder.set_position(0, 0);
    builder.set_blending_enabled(true);

    bn::affine_bg_ptr gris = builder.build();
    gris.set_priority(2);
    informacion.set_priority(1);

    // Capacidad de 96 sprites para evitar overflow en cartas con habilidades largas como Oricorio
    bn::vector<bn::sprite_ptr, 96> text_sprites;

    bn::vector<bn::sprite_ptr, 4> imagenes = dibuja_carta_full(id, -60, -70);
    for(bn::sprite_ptr& temp : imagenes) {
        temp.set_bg_priority(1);
    }

    bn::sprite_text_generator text_gen(common::variable_8x8_sprite_font);
    text_gen.set_left_alignment();
    text_gen.set_bg_priority(1);

    if(actual.es_pokemon()) {
        int y = -35;
        int y_primer_ataque = y;
        int y_segundo_ataque = y;

        if(actual.stage == 0) {
            text_gen.generate(-6, -75, "Básico", text_sprites);
        } else if(actual.stage == 1) {
            text_gen.generate(-6, -75, "Evolución", text_sprites);
        } else {
            text_gen.generate(-6, -75, "Fase 2", text_sprites);
        }

        text_gen.generate(50, -68, actual.nombre, text_sprites);

        bn::string<32> ps_texto = "PS ";
        ps_texto.append(bn::to_string<16>(actual.ps));
        text_gen.generate(-6, -61, ps_texto, text_sprites);

        for(int i = 0; i < actual.num_lineas; ++i) {
            bn::string_view linea(actual.lineas_texto[i]);
            if(linea == "---") {
                y_segundo_ataque = y;
            } else {
                if(text_sprites.size() < 86) {
                    text_gen.generate(-6, y, linea, text_sprites);
                }
                y += 14;
            }
        }

        if(actual.debilidad != 0 && text_sprites.size() < 90) {
            text_gen.generate(5, y + 14, "x2", text_sprites);
        }
        if(actual.resistencia != 0 && text_sprites.size() < 92) {
            text_gen.generate(35, y + 14, "-30", text_sprites);
        }
        if(text_sprites.size() < 94) {
            text_gen.generate(70, y + 14, "Retirada", text_sprites);
        }

        bn::vector<bn::sprite_ptr, 10> primer_ataque;
        bn::vector<bn::sprite_ptr, 10> segundo_ataque;
        bool tiene_habilidad = actual.tiene_habilidad;
        bool dos_ataques = actual.num_ataques > 1;

        if(actual.num_ataques > 0) {
            if(!tiene_habilidad) {
                primer_ataque = imprime_energias_costo(actual.ataques[0], -4, y_primer_ataque - 1);
                if(dos_ataques) {
                    segundo_ataque = imprime_energias_costo(actual.ataques[1], -4, y_segundo_ataque - 1);
                }
            } else {
                primer_ataque = imprime_energias_costo(actual.ataques[0], -4, y_segundo_ataque - 1);
            }
        }

        for(bn::sprite_ptr& a_mini : primer_ataque) {
            a_mini.set_bg_priority(1);
        }
        for(bn::sprite_ptr& b_mini : segundo_ataque) {
            b_mini.set_bg_priority(1);
        }

        bn::vector<bn::sprite_ptr, 2> ultimos;
        if(actual.debilidad != 0) {
            dibuja_mini_energia(actual.debilidad, 0, y + 14, ultimos);
        }
        if(actual.resistencia != 0) {
            dibuja_mini_energia(actual.resistencia, 30, y + 14, ultimos);
        }
        for(bn::sprite_ptr& mini : ultimos) {
            mini.set_bg_priority(1);
        }

        bn::vector<bn::sprite_ptr, 5> costo_retirada;
        int x_retirada = 78;
        for(int n = 0; n < actual.retirada; ++n) {
            dibuja_mini_energia(NORMAL, x_retirada, y + 22, costo_retirada);
            costo_retirada.back().set_bg_priority(1);
            x_retirada += 5;
        }

        int y_max = -4;
        int y_min = -int(actual.num_lineas) * 14 + 81;
        int y_act = -6;

        while(!bn::keypad::l_released() && !bn::keypad::b_pressed()) {
            if(bn::keypad::down_held() && y_act < y_max) {
                for(bn::sprite_ptr& linea : text_sprites) {
                    linea.set_y(linea.y() + 1);
                }
                for(bn::sprite_ptr& a_mini : primer_ataque) {
                    a_mini.set_y(a_mini.y() + 1);
                }
                for(bn::sprite_ptr& b_mini : segundo_ataque) {
                    b_mini.set_y(b_mini.y() + 1);
                }
                for(bn::sprite_ptr& mini : ultimos) {
                    mini.set_y(mini.y() + 1);
                }
                for(bn::sprite_ptr& mini : costo_retirada) {
                    mini.set_y(mini.y() + 1);
                }
                ++y_act;
            } else if(bn::keypad::up_held() && y_act > y_min) {
                for(bn::sprite_ptr& linea : text_sprites) {
                    linea.set_y(linea.y() - 1);
                }
                for(bn::sprite_ptr& a_mini : primer_ataque) {
                    a_mini.set_y(a_mini.y() - 1);
                }
                for(bn::sprite_ptr& b_mini : segundo_ataque) {
                    b_mini.set_y(b_mini.y() - 1);
                }
                for(bn::sprite_ptr& mini : ultimos) {
                    mini.set_y(mini.y() - 1);
                }
                for(bn::sprite_ptr& mini : costo_retirada) {
                    mini.set_y(mini.y() - 1);
                }
                --y_act;
            }
            bn::core::update();
        }
    } else {
        int y = -50;
        text_gen.generate(-6, -75, actual.nombre, text_sprites);

        for(int i = 0; i < actual.num_lineas; ++i) {
            if(text_sprites.size() < 90) {
                text_gen.generate(-6, y, actual.lineas_texto[i], text_sprites);
            }
            y += 14;
        }

        int y_max = -4;
        int y_min = -int(actual.num_lineas) * 14 + 100;
        int y_act = -6;

        while(!bn::keypad::l_released() && !bn::keypad::b_pressed()) {
            if(bn::keypad::down_held() && y_act < y_max) {
                for(bn::sprite_ptr& linea : text_sprites) {
                    linea.set_y(linea.y() + 1);
                }
                ++y_act;
            } else if(bn::keypad::up_held() && y_act > y_min) {
                for(bn::sprite_ptr& linea : text_sprites) {
                    linea.set_y(linea.y() - 1);
                }
                --y_act;
            }
            bn::core::update();
        }
    }

    bn::blending::set_transparency_alpha(1.0);
}
