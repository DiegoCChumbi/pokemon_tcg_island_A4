
@{{BLOCK(base_v_habilidad_bn_gfx)

@=======================================================================
@
@	base_v_habilidad_bn_gfx, 16x32@4, 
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
	.global base_v_habilidad_bn_gfxTiles		@ 256 unsigned chars
	.hidden base_v_habilidad_bn_gfxTiles
base_v_habilidad_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111110,0x78187810
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111111,0x15277777
	.word 0x77818110,0x77781810,0x77778710,0x77777710,0x77777710,0x77777710,0x77777710,0x77777710
	.word 0x12527777,0x17777777,0x17777777,0x17777777,0x17777777,0x17777777,0x17777777,0x17777777
	.word 0x77777710,0x77777710,0x77647710,0x77777710,0x47667710,0x64747710,0x77777710,0x77777710
	.word 0x17777777,0x17777777,0x17777777,0x17777777,0x17746676,0x17767447,0x17777777,0x17777777
	.word 0x22222210,0x77777710,0x11111110,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x12272222,0x17777777,0x11111111,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global base_v_habilidad_bn_gfxPal		@ 32 unsigned chars
	.hidden base_v_habilidad_bn_gfxPal
base_v_habilidad_bn_gfxPal:
	.hword 0x7C1B,0x0000,0x1084,0x0433,0x0433,0x18C6,0x1079,0x739D
	.hword 0x7FFF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(base_v_habilidad_bn_gfx)
