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

constexpr int MAX_ANCHO_TEXTO_PX = 116;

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

// Divide una unica cadena por '\n' y aplica word-wrap automatico en pixeles
int generar_texto_con_wrap(bn::sprite_text_generator& text_gen, const char* texto_cstr,
                           int x, int& y, int& y_segundo_ataque,
                           bn::vector<bn::sprite_ptr, 96>& text_sprites,
                           int max_sprites) {
    if(texto_cstr == nullptr) {
        return 0;
    }

    bn::string_view full(texto_cstr);
    int n = full.size();
    int pos = 0;
    int lineas_generadas = 0;

    while(pos <= n) {
        // Encontrar el fin del parrafo actual (hasta '\n' o fin de cadena)
        int fin_parrafo = pos;
        while(fin_parrafo < n && full[fin_parrafo] != '\n') {
            ++fin_parrafo;
        }

        bn::string_view parrafo = full.substr(pos, fin_parrafo - pos);

        if(parrafo == "---") {
            y_segundo_ataque = y;
        } else if(parrafo.empty() || parrafo == " ") {
            y += 14;
            ++lineas_generadas;
        } else {
            // Word-wrap por ancho real en pixeles
            int ini_linea = 0;
            int len_p = parrafo.size();
            while(ini_linea < len_p) {
                int mejor_fin = ini_linea;
                int ultimo_espacio = -1;
                int cur = ini_linea;

                while(cur < len_p) {
                    if(parrafo[cur] == ' ') {
                        ultimo_espacio = cur;
                    }
                    bn::string_view cand = parrafo.substr(ini_linea, cur - ini_linea + 1);
                    if(text_gen.width(cand) > MAX_ANCHO_TEXTO_PX) {
                        break;
                    }
                    mejor_fin = cur + 1;
                    ++cur;
                }

                // Si no cupo todo el parrafo restante y encontramos un espacio, cortar en el espacio
                if(mejor_fin < len_p && ultimo_espacio > ini_linea) {
                    mejor_fin = ultimo_espacio;
                }
                // Evitar bucle infinito si una sola palabra supera MAX_ANCHO_TEXTO_PX
                if(mejor_fin == ini_linea) {
                    mejor_fin = ini_linea + 1;
                }

                bn::string_view linea = parrafo.substr(ini_linea, mejor_fin - ini_linea);
                if(text_sprites.size() < max_sprites) {
                    text_gen.generate(x, y, linea, text_sprites);
                }
                y += 14;
                ++lineas_generadas;

                ini_linea = mejor_fin;
                while(ini_linea < len_p && parrafo[ini_linea] == ' ') {
                    ++ini_linea;
                }
            }
        }

        pos = fin_parrafo + 1;
    }

    return lineas_generadas;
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

        int num_lineas = generar_texto_con_wrap(
            text_gen, actual.texto, -6, y, y_segundo_ataque, text_sprites, 86);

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
        int y_min = -num_lineas * 14 + 81;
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
        int dummy_y2 = y;
        text_gen.generate(-6, -75, actual.nombre, text_sprites);

        int num_lineas = generar_texto_con_wrap(
            text_gen, actual.texto, -6, y, dummy_y2, text_sprites, 90);

        int y_max = -4;
        int y_min = -num_lineas * 14 + 100;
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
