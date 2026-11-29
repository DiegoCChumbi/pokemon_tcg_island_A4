#ifndef BN_SPRITE_ITEMS_SPR_VENDEDOR_H
#define BN_SPRITE_ITEMS_SPR_VENDEDOR_H

#include "bn_sprite_item.h"

//{{BLOCK(spr_vendedor_bn_gfx)

//======================================================================
//
//	spr_vendedor_bn_gfx, 16x192@4, 
//	+ palette 16 entries, not compressed
//	+ 48 tiles Metatiled by 2x2 not compressed
//	Total size: 32 + 1536 = 1568
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_SPR_VENDEDOR_BN_GFX_H
#define GRIT_SPR_VENDEDOR_BN_GFX_H

#define spr_vendedor_bn_gfxTilesLen 1536
extern const bn::tile spr_vendedor_bn_gfxTiles[48];

#define spr_vendedor_bn_gfxPalLen 32
extern const bn::color spr_vendedor_bn_gfxPal[16];

#endif // GRIT_SPR_VENDEDOR_BN_GFX_H

//}}BLOCK(spr_vendedor_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item spr_vendedor(sprite_shape_size(sprite_shape::SQUARE, sprite_size::NORMAL), 
            sprite_tiles_item(span<const tile>(spr_vendedor_bn_gfxTiles, 48), bpp_mode::BPP_4, compression_type::NONE, 12), 
            sprite_palette_item(span<const color>(spr_vendedor_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

