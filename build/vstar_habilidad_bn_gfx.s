
@{{BLOCK(vstar_habilidad_bn_gfx)

@=======================================================================
@
@	vstar_habilidad_bn_gfx, 16x32@4, 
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
	.global vstar_habilidad_bn_gfxTiles		@ 256 unsigned chars
	.hidden vstar_habilidad_bn_gfxTiles
vstar_habilidad_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xCCCCCCC0,0x67C767C0
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xCCCCCCCC,0xC6666666
	.word 0x667C7CC0,0x6667C7C0,0x666676C0,0x666666C0,0x666666C0,0x666666C0,0x666666C0,0x666666C0
	.word 0xC6666666,0xC6666666,0xC6666666,0xC6666666,0xC6666666,0xC6666666,0xC6666666,0xC6666666
	.word 0x666666C0,0x666666C0,0x666666C0,0x9BBB87C0,0x225511C0,0x322421C0,0x552511C0,0x515112C0
	.word 0xC6666666,0xC6666666,0xC6666666,0xC77BBB99,0xC2214223,0xC114223A,0xC125255A,0xC2115555
	.word 0xCCCCCCC0,0x666666C0,0xCCCCCCC0,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x8CC6BCCC,0xC7666666,0xCC8CCCCC,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global vstar_habilidad_bn_gfxPal		@ 32 unsigned chars
	.hidden vstar_habilidad_bn_gfxPal
vstar_habilidad_bn_gfxPal:
	.hword 0x7C1B,0x0442,0x0842,0x1489,0x3505,0x1059,0x7A90,0x26DB
	.hword 0x26DB,0x2ADB,0x77DD,0x7FFE,0x7FFF,0x0000,0x0000,0x0000

@}}BLOCK(vstar_habilidad_bn_gfx)
