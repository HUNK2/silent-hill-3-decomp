/* FUN_00336a50, 108 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_spline_catmull_rom
math_spline_catmull_rom:
	mfc1 $a2, $f12
	lui $v1, 0x3f00
	qmtc2 $a2, $vf1
	lqc2 $vf16, 0x0($a1)
	lqc2 $vf17, 0x10($a1)
	lqc2 $vf18, 0x20($a1)
	vmul.x $vf2, $vf1, $vf1
	lqc2 $vf19, 0x30($a1)
	vmul.x $vf3, $vf2, $vf1
	qmtc2 $v1, $vf11
	vsub.xyz $vf4, $vf18, $vf16
	vsub.xyz $vf5, $vf19, $vf17
	vsub.x $vf8, $vf3, $vf2
	vsub.x $vf7, $vf1, $vf2
	vmulx.xyz $vf4, $vf4, $vf11x
	vmulx.xyz $vf5, $vf5, $vf11x
	vadd.x $vf10, $vf8, $vf8
	vsubw.x $vf6, $vf2, $vf0w
	vadd.x $vf7, $vf8, $vf7
	vmulax.xyz ACC, $vf5, $vf8x
	vsub.x $vf9, $vf2, $vf10
	vsub.x $vf6, $vf10, $vf6
	vmaddax.xyz ACC, $vf4, $vf7x
	vmaddax.xyz ACC, $vf18, $vf9x
	vmaddx.xyz $vf24, $vf17, $vf6x
	jr $ra
	 sqc2 $vf24, 0x0($a0)
