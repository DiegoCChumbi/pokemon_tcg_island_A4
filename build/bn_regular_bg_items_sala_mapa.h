#ifndef BN_REGULAR_BG_ITEMS_SALA_MAPA_H
#define BN_REGULAR_BG_ITEMS_SALA_MAPA_H

#include "bn_regular_bg_item.h"

//{{BLOCK(sala_mapa_bn_gfx)

//======================================================================
//
//	sala_mapa_bn_gfx, 256x256@4, 
//	+ palette 16 entries, not compressed
//	+ 9 tiles (t|f|p reduced) not compressed
//	+ regular map (flat), not compressed, 32x32 
//	Total size: 32 + 288 + 2048 = 2368
//
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_SALA_MAPA_BN_GFX_H
#define GRIT_SALA_MAPA_BN_GFX_H

#define sala_mapa_bn_gfxTilesLen 288
extern const bn::tile sala_mapa_bn_gfxTiles[9];

#define sala_mapa_bn_gfxMapLen 2048
extern const bn::regular_bg_map_cell sala_mapa_bn_gfxMap[1024];

#define sala_mapa_bn_gfxPalLen 32
extern const bn::color sala_mapa_bn_gfxPal[16];

#endif // GRIT_SALA_MAPA_BN_GFX_H

//}}BLOCK(sala_mapa_bn_gfx)

namespace bn::regular_bg_items
{
    constexpr inline regular_bg_item sala_mapa(
            regular_bg_tiles_item(span<const tile>(sala_mapa_bn_gfxTiles, 9), bpp_mode::BPP_4, compression_type::NONE), 
            bg_palette_item(span<const color>(sala_mapa_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE),
            regular_bg_map_item(sala_mapa_bn_gfxMap[0], size(32, 32), compression_type::NONE, 1, false));
}

#endif

