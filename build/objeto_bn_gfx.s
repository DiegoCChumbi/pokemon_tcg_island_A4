
@{{BLOCK(objeto_bn_gfx)

@=======================================================================
@
@	objeto_bn_gfx, 16x32@4, 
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
	.global objeto_bn_gfxTiles		@ 256 unsigned chars
	.hidden objeto_bn_gfxTiles
objeto_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xCCCCCCC0,0xDDBBBBC0
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xCCCCCCCC,0xC676EEEE
	.word 0xE5225DC0,0xAAAAADC0,0xAAAAA9C0,0xAAAAADC0,0xAAAAA9C0,0xAAAAADC0,0xAAAAA9C0,0xAAAAADC0
	.word 0xCDEEEEEE,0xCDAAAAAA,0xC9AAAAAA,0xCDAAAAAA,0xC9AAAAAA,0xCDAAAAAA,0xC9AAAAAA,0xCDAAAAAA
	.word 0xEEEEE9C0,0xEE141DC0,0xEEEEE9C0,0x41E41DC0,0xEE41E9C0,0xE52E2DC0,0x2E52E9C0,0xEEEEEDC0
	.word 0xC9EEEEEE,0xCDEEEEEE,0xC9EEEEEE,0xCD514E14,0xC9E4E441,0xCD2522E5,0xC9E25E25,0xCDEEEEEE
	.word 0x8DDDD9C0,0x88DDDDC0,0xCCCCCCC0,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0xC9888888,0xCDD88888,0xCCCCCCCC,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global objeto_bn_gfxPal		@ 32 unsigned chars
	.hidden objeto_bn_gfxPal
objeto_bn_gfxPal:
	.hword 0x7C1B,0x0C83,0x1084,0x0433,0x18C6,0x2108,0x5DC2,0x5DC3
	.hword 0x61E6,0x5E4B,0x5695,0x56B5,0x339F,0x7BDE,0x7BDE,0x0000

@}}BLOCK(objeto_bn_gfx)
