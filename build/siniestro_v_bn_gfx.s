
@{{BLOCK(siniestro_v_bn_gfx)

@=======================================================================
@
@	siniestro_v_bn_gfx, 16x32@4, 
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
	.global siniestro_v_bn_gfxTiles		@ 256 unsigned chars
	.hidden siniestro_v_bn_gfxTiles
siniestro_v_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111110,0x37173710
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111111,0x16533333
	.word 0x33717110,0x33371710,0x33337310,0x33333310,0x33333310,0x33333310,0x33333310,0x33333310
	.word 0x15653333,0x13333333,0x13333333,0x13333333,0x13333333,0x13333333,0x13333333,0x13333333
	.word 0x33333310,0x33333310,0x33653310,0x33333310,0x53663310,0x65353310,0x33333310,0x33333310
	.word 0x13333333,0x13333333,0x13333333,0x13333333,0x13356636,0x13363553,0x13333333,0x13333333
	.word 0x22222210,0x33333310,0x11111110,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x12232222,0x13333333,0x11111111,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global siniestro_v_bn_gfxPal		@ 32 unsigned chars
	.hidden siniestro_v_bn_gfxPal
siniestro_v_bn_gfxPal:
	.hword 0x7C1B,0x0000,0x1084,0x14C0,0x3CE3,0x6739,0x77BD,0x7FFF
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(siniestro_v_bn_gfx)
