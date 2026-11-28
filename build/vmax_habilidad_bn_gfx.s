
@{{BLOCK(vmax_habilidad_bn_gfx)

@=======================================================================
@
@	vmax_habilidad_bn_gfx, 16x32@4, 
@	+ palette 16 entries, not compressed
@	+ 8 tiles Metatiled by 2x4 not compressed
@	Total size: 32 + 256 = 288
@
@	Time-stamp: 2026-11-28, 13:04:11
@	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
@	( http://www.coranac.com/projects/#grit )
@
@=======================================================================

	.section .rodata
	.align	2
	.global vmax_habilidad_bn_gfxTiles		@ 256 unsigned chars
	.hidden vmax_habilidad_bn_gfxTiles
vmax_habilidad_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111110,0xAE1E7E10
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111111,0x122CCCCC
	.word 0xAAE1E110,0xAAAE1E10,0xAAA6E710,0xAAA66710,0xAABB7510,0xABB85510,0xBB888810,0xBB888810
	.word 0x1222CCCC,0x1CCCCCCC,0x1CCCDDDD,0x1CCCDDDD,0x1DDCADAA,0x1DDAAAAA,0x1AA666AA,0x1AA666AA
	.word 0xBB888810,0xB8889910,0xB8449910,0x88899910,0x44949910,0x48499910,0x58999910,0x58999910
	.word 0x16666666,0x166667BB,0x166667BB,0x1B777755,0x17746445,0x16664444,0x16666655,0x16666755
	.word 0x22222210,0x89999910,0x11111110,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x12262222,0x16666755,0x11111111,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global vmax_habilidad_bn_gfxPal		@ 32 unsigned chars
	.hidden vmax_habilidad_bn_gfxPal
vmax_habilidad_bn_gfxPal:
	.hword 0x7C1B,0x0000,0x1084,0x0433,0x1059,0x44AF,0x28D9,0x4116
	.hword 0x4D4F,0x59A7,0x31BA,0x55D6,0x163D,0x36BD,0x7FFF,0x0000

@}}BLOCK(vmax_habilidad_bn_gfx)
