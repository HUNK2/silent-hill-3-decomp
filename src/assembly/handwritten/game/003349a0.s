/* FUN_003349a0, 116 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vu_sin_cos_xyz
math_vu_sin_cos_xyz:
	addiu $v1, $gp, -0x7fa0
	vmul.xyzw $vf2, $vf26, $vf26
	lqc2 $vf13, 0x0($v1)
	lqc2 $vf14, 0x10($v1)
	lqc2 $vf15, 0x20($v1)
	vmul.xyzw $vf3, $vf26, $vf2
	vmul.xyzw $vf4, $vf2, $vf2
	vmul.xyzw $vf5, $vf2, $vf3
	vmul.xyzw $vf6, $vf3, $vf3
	vmul.xyzw $vf7, $vf3, $vf4
	vmul.xyzw $vf8, $vf4, $vf4
	vmul.xyzw $vf9, $vf4, $vf5
	vmul.xyzw $vf10, $vf5, $vf5
	vmul.xyzw $vf11, $vf5, $vf6
	vmul.xyzw $vf12, $vf6, $vf6
	vaddax.xyz ACC, $vf26, $vf0x
	vmaddax.xyz ACC, $vf3, $vf13x
	vmadday.xyz ACC, $vf5, $vf13y
	vmaddaz.xyz ACC, $vf7, $vf13z
	vmaddaw.xyz ACC, $vf9, $vf13w
	vmaddx.xyz $vf24, $vf11, $vf15x
	vaddaw.xyz ACC, $vf0, $vf0w
	vmaddax.xyz ACC, $vf2, $vf14x
	vmadday.xyz ACC, $vf4, $vf14y
	vmaddaz.xyz ACC, $vf6, $vf14z
	vmaddaw.xyz ACC, $vf8, $vf14w
	vmaddaz.xyz ACC, $vf10, $vf15z
	jr $ra
	 vmaddw.xyz $vf25, $vf12, $vf15w
