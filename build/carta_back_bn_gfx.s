
@{{BLOCK(carta_back_bn_gfx)

@=======================================================================
@
@	carta_back_bn_gfx, 16x32@4, 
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
	.global carta_back_bn_gfxTiles		@ 256 unsigned chars
	.hidden carta_back_bn_gfxTiles
carta_back_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x22222220,0x44444420
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x22222222,0x26664644
	.word 0x44444420,0x55455420,0x56555420,0x55645420,0x64664420,0x36464420,0x13464420,0x71644420
	.word 0x24666466,0x26556556,0x26455555,0x24545556,0x24444466,0x24444633,0x24446333,0x24446331
	.word 0x18644420,0x86444420,0x64444420,0x44444420,0x44444420,0x55455420,0x55554620,0x55565620
	.word 0x24446888,0x24444688,0x24446666,0x24466444,0x24664644,0x24556554,0x24555455,0x24564556
	.word 0x64646420,0x66466420,0x22222220,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x24444666,0x24444446,0x22222222,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global carta_back_bn_gfxPal		@ 32 unsigned chars
	.hidden carta_back_bn_gfxPal
carta_back_bn_gfxPal:
	.hword 0x7C1B,0x0000,0x3CE3,0x1978,0x51CA,0x22FD,0x6717,0x7398
	.hword 0x739C,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(carta_back_bn_gfx)
