#ifndef BN_SPRITE_ITEMS_SINIESTRO_HABILIDAD_H
#define BN_SPRITE_ITEMS_SINIESTRO_HABILIDAD_H

#include "bn_sprite_item.h"

//{{BLOCK(siniestro_habilidad_bn_gfx)

//======================================================================
//
//	siniestro_habilidad_bn_gfx, 16x32@4, 
//	+ palette 16 entries, not compressed
//	+ 8 tiles Metatiled by 2x4 not compressed
//	Total size: 32 + 256 = 288
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_SINIESTRO_HABILIDAD_BN_GFX_H
#define GRIT_SINIESTRO_HABILIDAD_BN_GFX_H

#define siniestro_habilidad_bn_gfxTilesLen 256
extern const bn::tile siniestro_habilidad_bn_gfxTiles[8];

#define siniestro_habilidad_bn_gfxPalLen 32
extern const bn::color siniestro_habilidad_bn_gfxPal[16];

#endif // GRIT_SINIESTRO_HABILIDAD_BN_GFX_H

//}}BLOCK(siniestro_habilidad_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item siniestro_habilidad(sprite_shape_size(sprite_shape::TALL, sprite_size::BIG), 
            sprite_tiles_item(span<const tile>(siniestro_habilidad_bn_gfxTiles, 8), bpp_mode::BPP_4, compression_type::NONE, 1), 
            sprite_palette_item(span<const color>(siniestro_habilidad_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

