
@{{BLOCK(energia_golpe_fusion_bn_gfx)

@=======================================================================
@
@	energia_golpe_fusion_bn_gfx, 16x32@4, 
@	+ palette 16 entries, not compressed
@	+ 8 tiles Metatiled by 2x4 not compressed
@	Total size: 32 + 256 = 288
@
@	Time-stamp: 2026-11-28, 17:51:33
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
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x88888888,0x87777777
	.word 0x3333A480,0x633A4B80,0x55A4BB80,0x455BBB80,0x545B2280,0x45522280,0x952B2280,0x9B22B280
	.word 0x8333A333,0x8A333A66,0x8AA33664,0x83AA1146,0x833A1414,0x83331149,0x833A4994,0x83A44B99
	.word 0x22B22B80,0x222BBB80,0x77777780,0xCCCCC780,0xCC7CC780,0x7CCC7780,0xCC7CC780,0xC7CCC780
	.word 0x8A44B222,0x844B2222,0x87777777,0x87CCCCCC,0x877CC7C7,0x87CCC7CC,0x87C7CCCC,0x877CCC7C
	.word 0xCCC7C780,0x77777780,0x88888880,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x87CCCCC7,0x87777777,0x88888888,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global energia_golpe_fusion_bn_gfxPal		@ 32 unsigned chars
	.hidden energia_golpe_fusion_bn_gfxPal
energia_golpe_fusion_bn_gfxPal:
	.hword 0x7C1B,0x274A,0x72A0,0x757A,0x7FFE,0x44C4,0x29FC,0x6339
	.hword 0x339F,0x6F29,0x76DA,0x7332,0x56B5,0x0000,0x0000,0x0000

@}}BLOCK(energia_golpe_fusion_bn_gfx)
