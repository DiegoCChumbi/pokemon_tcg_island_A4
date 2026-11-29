#ifndef FUENTE_COMPACTA_H
#define FUENTE_COMPACTA_H

#include "bn_sprite_font.h"
#include "bn_sprite_items_fuente_compacta.h"
#include "bn_utf8_characters_map.h"

constexpr bn::utf8_character fuente_compacta_utf8_characters[] = {
    "Á", "É", "Í", "Ó", "Ú", "Ü", "Ñ", "á", "é", "í", "ó", "ú", "ü", "ñ", "¡", "¿"
};

constexpr int8_t fuente_compacta_character_widths[] = {
    3,  // space
    2,  // !
    4,  // "
    6,  // #
    6,  // $
    6,  // %
    5,  // &
    2,  // '
    3,  // (
    3,  // )
    4,  // *
    6,  // +
    3,  // ,
    4,  // -
    2,  // .
    5,  // /
    5,  // 0
    4,  // 1
    5,  // 2
    5,  // 3
    5,  // 4
    5,  // 5
    5,  // 6
    5,  // 7
    5,  // 8
    5,  // 9
    2,  // :
    3,  // ;
    4,  // <
    4,  // =
    4,  // >
    5,  // ?
    6,  // @
    5,  // A
    5,  // B
    5,  // C
    5,  // D
    5,  // E
    5,  // F
    5,  // G
    5,  // H
    4,  // I
    5,  // J
    5,  // K
    5,  // L
    6,  // M
    5,  // N
    5,  // O
    5,  // P
    6,  // Q
    5,  // R
    5,  // S
    6,  // T
    5,  // U
    5,  // V
    6,  // W
    5,  // X
    6,  // Y
    5,  // Z
    3,  // [
    5,  // backslash
    3,  // ]
    4,  // ^
    5,  // _
    3,  // `
    5,  // a
    5,  // b
    5,  // c
    5,  // d
    5,  // e
    4,  // f
    5,  // g
    5,  // h
    2,  // i
    3,  // j
    4,  // k
    2,  // l
    6,  // m
    5,  // n
    5,  // o
    5,  // p
    5,  // q
    5,  // r
    5,  // s
    4,  // t
    5,  // u
    5,  // v
    6,  // w
    5,  // x
    5,  // y
    5,  // z
    4,  // {
    2,  // |
    4,  // }
    5,  // ~
    5,  // Á
    5,  // É
    4,  // Í
    5,  // Ó
    5,  // Ú
    5,  // Ü
    5,  // Ñ
    5,  // á
    5,  // é
    3,  // í
    5,  // ó
    5,  // ú
    5,  // ü
    5,  // ñ
    2,  // ¡
    5,  // ¿
};

constexpr bn::span<const bn::utf8_character> fuente_compacta_utf8_characters_span(
    fuente_compacta_utf8_characters);

constexpr auto fuente_compacta_utf8_characters_map =
    bn::utf8_characters_map<fuente_compacta_utf8_characters_span>();

constexpr bn::sprite_font fuente_compacta_sprite_font(
    bn::sprite_items::fuente_compacta,
    fuente_compacta_utf8_characters_map.reference(),
    fuente_compacta_character_widths);

#endif // FUENTE_COMPACTA_H
