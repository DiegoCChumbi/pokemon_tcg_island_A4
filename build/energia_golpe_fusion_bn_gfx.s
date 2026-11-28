
@{{BLOCK(energia_golpe_fusion_bn_gfx)

@=======================================================================
@
@	energia_golpe_fusion_bn_gfx, 16x32@4, 
@	+ palette 16 entries, not compressed
@	+ 8 tiles Metatiled by 2x4 not compressed
@	Total size: 32 + 256 = 288
@
@	Time-stamp: 2026-11-28, 14:27:39
@	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
@	( http://www.coranac.com/projects/#grit )
@
@=======================================================================

	.section .rodata
	.align	2
	.global energia_golpe_fusion_bn_gfxTiles		@ 256 unsigned chars
	.hidden energia_golpe_fusion_bn_gfxTiles
energia_golpe_fusion_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x88888880,0x77777780
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x88888888,0x83377777
	.word 0x22222280,0x22222280,0x44444480,0x62222280,0x66111180,0x55111180,0x35522280,0x33554480
	.word 0x83322222,0x82222226,0x84444446,0x82222266,0x81111666,0x81111555,0x82225533,0x84455333
	.word 0x33552280,0x33554480,0x35564480,0x55666280,0x11166180,0x22222680,0x44444480,0x22222280
	.word 0x82255333,0x84455333,0x84465533,0x82666555,0x81661111,0x86222222,0x84444444,0x82222222
	.word 0x22222280,0x77777780,0x88888880,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x82222222,0x87777777,0x88888888,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global energia_golpe_fusion_bn_gfxPal		@ 32 unsigned chars
	.hidden energia_golpe_fusion_bn_gfxPal
energia_golpe_fusion_bn_gfxPal:
	.hword 0x7C1B,0x4D80,0x72A0,0x76E9,0x7B75,0x7312,0x7356,0x6339
	.hword 0x339F,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(energia_golpe_fusion_bn_gfx)
