#ifndef BN_SPRITE_ITEMS_SINIESTRO_V_HABILIDAD_H
#define BN_SPRITE_ITEMS_SINIESTRO_V_HABILIDAD_H

#include "bn_sprite_item.h"

//{{BLOCK(siniestro_v_habilidad_bn_gfx)

//======================================================================
//
//	siniestro_v_habilidad_bn_gfx, 64x64@4, 
//	+ palette 16 entries, not compressed
//	+ 64 tiles Metatiled by 8x8 not compressed
//	Total size: 32 + 2048 = 2080
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_SINIESTRO_V_HABILIDAD_BN_GFX_H
#define GRIT_SINIESTRO_V_HABILIDAD_BN_GFX_H

#define siniestro_v_habilidad_bn_gfxTilesLen 2048
extern const bn::tile siniestro_v_habilidad_bn_gfxTiles[64];

#define siniestro_v_habilidad_bn_gfxPalLen 32
extern const bn::color siniestro_v_habilidad_bn_gfxPal[16];

#endif // GRIT_SINIESTRO_V_HABILIDAD_BN_GFX_H

//}}BLOCK(siniestro_v_habilidad_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item siniestro_v_habilidad(sprite_shape_size(sprite_shape::SQUARE, sprite_size::HUGE), 
            sprite_tiles_item(span<const tile>(siniestro_v_habilidad_bn_gfxTiles, 64), bpp_mode::BPP_4, compression_type::NONE, 1), 
            sprite_palette_item(span<const color>(siniestro_v_habilidad_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

