
@{{BLOCK(siniestro_habilidad_bn_gfx)

@=======================================================================
@
@	siniestro_habilidad_bn_gfx, 16x32@4, 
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
	.global siniestro_habilidad_bn_gfxTiles		@ 256 unsigned chars
	.hidden siniestro_habilidad_bn_gfxTiles
siniestro_habilidad_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x88888880,0x77997780
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x88888888,0x89171111
	.word 0x11111180,0x66666180,0x66666180,0x66666180,0x66666180,0x66666180,0x66666180,0x77777180
	.word 0x81111111,0x81666666,0x81666666,0x81666666,0x81666666,0x81666666,0x81666666,0x81777777
	.word 0x11111180,0x11424180,0x11111180,0x54154180,0x11541180,0x11111180,0x11111180,0x11111180
	.word 0x81111111,0x81111111,0x81111111,0x81145145,0x81151554,0x81111111,0x81111111,0x81111111
	.word 0x66666680,0x11111180,0x88888880,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x86661666,0x81111111,0x88888888,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global siniestro_habilidad_bn_gfxPal		@ 32 unsigned chars
	.hidden siniestro_habilidad_bn_gfxPal
siniestro_habilidad_bn_gfxPal:
	.hword 0x7C1B,0x14C0,0x1079,0x1079,0x14B3,0x18D9,0x5695,0x6739
	.hword 0x339F,0x77BD,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(siniestro_habilidad_bn_gfx)
