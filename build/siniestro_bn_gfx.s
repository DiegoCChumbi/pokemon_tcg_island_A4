
@{{BLOCK(siniestro_bn_gfx)

@=======================================================================
@
@	siniestro_bn_gfx, 16x32@4, 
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
	.global siniestro_bn_gfxTiles		@ 256 unsigned chars
	.hidden siniestro_bn_gfxTiles
siniestro_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x66666660,0x44774460
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x66666666,0x67141111
	.word 0x11111160,0x33333160,0x33333160,0x33333160,0x33333160,0x33333160,0x33333160,0x44444160
	.word 0x61111111,0x61333333,0x61333333,0x61333333,0x61333333,0x61333333,0x61333333,0x61444444
	.word 0x11111160,0x11757160,0x11111160,0x57157160,0x11571160,0x11111160,0x11111160,0x11111160
	.word 0x61111111,0x61111111,0x61111111,0x61175175,0x61151557,0x61111111,0x61111111,0x61111111
	.word 0x33333360,0x11111160,0x66666660,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x63331333,0x61111111,0x66666666,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global siniestro_bn_gfxPal		@ 32 unsigned chars
	.hidden siniestro_bn_gfxPal
siniestro_bn_gfxPal:
	.hword 0x7C1B,0x14C0,0x3CE3,0x5695,0x6739,0x6739,0x339F,0x77BD
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(siniestro_bn_gfx)
