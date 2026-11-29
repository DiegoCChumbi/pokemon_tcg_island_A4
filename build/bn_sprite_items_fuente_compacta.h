#ifndef BN_SPRITE_ITEMS_FUENTE_COMPACTA_H
#define BN_SPRITE_ITEMS_FUENTE_COMPACTA_H

#include "bn_sprite_item.h"

//{{BLOCK(fuente_compacta_bn_gfx)

//======================================================================
//
//	fuente_compacta_bn_gfx, 8x880@4, 
//	+ palette 16 entries, not compressed
//	+ 110 tiles not compressed
//	Total size: 32 + 3520 = 3552
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_FUENTE_COMPACTA_BN_GFX_H
#define GRIT_FUENTE_COMPACTA_BN_GFX_H

#define fuente_compacta_bn_gfxTilesLen 3520
extern const bn::tile fuente_compacta_bn_gfxTiles[110];

#define fuente_compacta_bn_gfxPalLen 32
extern const bn::color fuente_compacta_bn_gfxPal[16];

#endif // GRIT_FUENTE_COMPACTA_BN_GFX_H

//}}BLOCK(fuente_compacta_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item fuente_compacta(sprite_shape_size(sprite_shape::SQUARE, sprite_size::SMALL), 
            sprite_tiles_item(span<const tile>(fuente_compacta_bn_gfxTiles, 110), bpp_mode::BPP_4, compression_type::NONE, 110), 
            sprite_palette_item(span<const color>(fuente_compacta_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

