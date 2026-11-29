#ifndef BN_SPRITE_ITEMS_COIN_H
#define BN_SPRITE_ITEMS_COIN_H

#include "bn_sprite_item.h"

//{{BLOCK(coin_bn_gfx)

//======================================================================
//
//	coin_bn_gfx, 32x256@4, 
//	+ palette 16 entries, not compressed
//	+ 128 tiles Metatiled by 4x4 not compressed
//	Total size: 32 + 4096 = 4128
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_COIN_BN_GFX_H
#define GRIT_COIN_BN_GFX_H

#define coin_bn_gfxTilesLen 4096
extern const bn::tile coin_bn_gfxTiles[128];

#define coin_bn_gfxPalLen 32
extern const bn::color coin_bn_gfxPal[16];

#endif // GRIT_COIN_BN_GFX_H

//}}BLOCK(coin_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item coin(sprite_shape_size(sprite_shape::SQUARE, sprite_size::BIG), 
            sprite_tiles_item(span<const tile>(coin_bn_gfxTiles, 128), bpp_mode::BPP_4, compression_type::NONE, 8), 
            sprite_palette_item(span<const color>(coin_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

