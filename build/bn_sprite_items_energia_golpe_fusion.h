#ifndef BN_SPRITE_ITEMS_ENERGIA_GOLPE_FUSION_H
#define BN_SPRITE_ITEMS_ENERGIA_GOLPE_FUSION_H

#include "bn_sprite_item.h"

//{{BLOCK(energia_golpe_fusion_bn_gfx)

//======================================================================
//
//	energia_golpe_fusion_bn_gfx, 16x32@4, 
//	+ palette 16 entries, not compressed
//	+ 8 tiles Metatiled by 2x4 not compressed
//	Total size: 32 + 256 = 288
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_ENERGIA_GOLPE_FUSION_BN_GFX_H
#define GRIT_ENERGIA_GOLPE_FUSION_BN_GFX_H

#define energia_golpe_fusion_bn_gfxTilesLen 256
extern const bn::tile energia_golpe_fusion_bn_gfxTiles[8];

#define energia_golpe_fusion_bn_gfxPalLen 32
extern const bn::color energia_golpe_fusion_bn_gfxPal[16];

#endif // GRIT_ENERGIA_GOLPE_FUSION_BN_GFX_H

//}}BLOCK(energia_golpe_fusion_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item energia_golpe_fusion(sprite_shape_size(sprite_shape::TALL, sprite_size::BIG), 
            sprite_tiles_item(span<const tile>(energia_golpe_fusion_bn_gfxTiles, 8), bpp_mode::BPP_4, compression_type::NONE, 1), 
            sprite_palette_item(span<const color>(energia_golpe_fusion_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

