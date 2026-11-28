
@{{BLOCK(vstar_bn_gfx)

@=======================================================================
@
@	vstar_bn_gfx, 16x32@4, 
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
	.global vstar_bn_gfxTiles		@ 256 unsigned chars
	.hidden vstar_bn_gfxTiles
vstar_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xDDDDDDD0,0x56D656D0
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xDDDDDDDD,0xD5555555
	.word 0x556D6DD0,0x5556D6D0,0x555565D0,0x555555D0,0x555555D0,0x555555D0,0x555555D0,0x555555D0
	.word 0xD5555555,0xD5555555,0xD5555555,0xD5555555,0xD5555555,0xD5555555,0xD5555555,0xD5555555
	.word 0x555555D0,0x555555D0,0x555555D0,0x8CCC76D0,0x22AA11D0,0x322421D0,0x992A11D0,0xA1A112D0
	.word 0xD5555555,0xD5555555,0xD5555555,0xD66CCC88,0xD2214223,0xD114223B,0xD12A29AB,0xD211AAAA
	.word 0xDDDDDDD0,0x555555D0,0xDDDDDDD0,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x7DD5CDDD,0xD6555555,0xDD7DDDDD,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global vstar_bn_gfxPal		@ 32 unsigned chars
	.hidden vstar_bn_gfxPal
vstar_bn_gfxPal:
	.hword 0x7C1B,0x0442,0x0842,0x1489,0x3505,0x7A90,0x26DB,0x26DB
	.hword 0x2ADB,0x6B5A,0x6B7A,0x77DD,0x7FFE,0x7FFF,0x0000,0x0000

@}}BLOCK(vstar_bn_gfx)
