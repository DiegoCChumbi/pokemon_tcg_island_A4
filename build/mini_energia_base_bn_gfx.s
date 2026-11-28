
@{{BLOCK(mini_energia_base_bn_gfx)

@=======================================================================
@
@	mini_energia_base_bn_gfx, 8x8@4, 
@	+ palette 16 entries, not compressed
@	+ 1 tiles not compressed
@	Total size: 32 + 32 = 64
@
@	Time-stamp: 2026-11-28, 13:04:11
@	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
@	( http://www.coranac.com/projects/#grit )
@
@=======================================================================

	.section .rodata
	.align	2
	.global mini_energia_base_bn_gfxTiles		@ 32 unsigned chars
	.hidden mini_energia_base_bn_gfxTiles
mini_energia_base_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00220000,0x01451000,0x01531000,0x00220000,0x00000000

	.section .rodata
	.align	2
	.global mini_energia_base_bn_gfxPal		@ 32 unsigned chars
	.hidden mini_energia_base_bn_gfxPal
mini_energia_base_bn_gfxPal:
	.hword 0x7C1B,0x0000,0x0000,0x6739,0x77BD,0x7FFF,0x0000,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(mini_energia_base_bn_gfx)
