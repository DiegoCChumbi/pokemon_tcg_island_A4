
@{{BLOCK(base_habilidad_bn_gfx)

@=======================================================================
@
@	base_habilidad_bn_gfx, 16x32@4, 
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
	.global base_habilidad_bn_gfxTiles		@ 256 unsigned chars
	.hidden base_habilidad_bn_gfxTiles
base_habilidad_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x88888880,0x11336680
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x88888888,0x81737777
	.word 0x77777780,0x55555780,0x55555780,0x55555780,0x55555780,0x55555780,0x55555780,0x66666780
	.word 0x87777777,0x87555555,0x87555555,0x87555555,0x87555555,0x87555555,0x87555555,0x87666666
	.word 0x77777780,0x77242780,0x77777780,0x42742780,0x77427780,0x77777780,0x77777780,0x77777780
	.word 0x87777777,0x87777777,0x87777777,0x87724724,0x87747442,0x87777777,0x87777777,0x87777777
	.word 0x55555580,0x77777780,0x88888880,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x85557555,0x87777777,0x88888888,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global base_habilidad_bn_gfxPal		@ 32 unsigned chars
	.hidden base_habilidad_bn_gfxPal
base_habilidad_bn_gfxPal:
	.hword 0x7C1B,0x1084,0x0433,0x18C6,0x1079,0x5695,0x6739,0x739D
	.hword 0x339F,0x0433,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(base_habilidad_bn_gfx)
