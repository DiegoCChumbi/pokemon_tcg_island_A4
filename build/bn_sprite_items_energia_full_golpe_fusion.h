#ifndef BN_SPRITE_ITEMS_ENERGIA_FULL_GOLPE_FUSION_H
#define BN_SPRITE_ITEMS_ENERGIA_FULL_GOLPE_FUSION_H

#include "bn_sprite_item.h"

//{{BLOCK(energia_full_golpe_fusion_bn_gfx)

//======================================================================
//
//	energia_full_golpe_fusion_bn_gfx, 64x192@4, 
//	+ palette 16 entries, not compressed
//	+ 192 tiles Metatiled by 8x8 not compressed
//	Total size: 32 + 6144 = 6176
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_ENERGIA_FULL_GOLPE_FUSION_BN_GFX_H
#define GRIT_ENERGIA_FULL_GOLPE_FUSION_BN_GFX_H

#define energia_full_golpe_fusion_bn_gfxTilesLen 6144
extern const bn::tile energia_full_golpe_fusion_bn_gfxTiles[192];

#define energia_full_golpe_fusion_bn_gfxPalLen 32
extern const bn::color energia_full_golpe_fusion_bn_gfxPal[16];

#endif // GRIT_ENERGIA_FULL_GOLPE_FUSION_BN_GFX_H

//}}BLOCK(energia_full_golpe_fusion_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item energia_full_golpe_fusion(sprite_shape_size(sprite_shape::SQUARE, sprite_size::HUGE), 
            sprite_tiles_item(span<const tile>(energia_full_golpe_fusion_bn_gfxTiles, 192), bpp_mode::BPP_4, compression_type::NONE, 3), 
            sprite_palette_item(span<const color>(energia_full_golpe_fusion_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

