
@{{BLOCK(base_v_bn_gfx)

@=======================================================================
@
@	base_v_bn_gfx, 16x32@4, 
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
	.global base_v_bn_gfxTiles		@ 256 unsigned chars
	.hidden base_v_bn_gfxTiles
base_v_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111110,0x56165610
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111111,0x13255555
	.word 0x55616110,0x55561610,0x55556510,0x55555510,0x55555510,0x55555510,0x55555510,0x55555510
	.word 0x12325555,0x15555555,0x15555555,0x15555555,0x15555555,0x15555555,0x15555555,0x15555555
	.word 0x55555510,0x55555510,0x55325510,0x55555510,0x25335510,0x32525510,0x55555510,0x55555510
	.word 0x15555555,0x15555555,0x15555555,0x15555555,0x15523353,0x15535225,0x15555555,0x15555555
	.word 0x22222210,0x55555510,0x11111110,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x12252222,0x15555555,0x11111111,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global base_v_bn_gfxPal		@ 32 unsigned chars
	.hidden base_v_bn_gfxPal
base_v_bn_gfxPal:
	.hword 0x7C1B,0x0000,0x1084,0x18C6,0x3CE3,0x739D,0x7FFF,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(base_v_bn_gfx)
