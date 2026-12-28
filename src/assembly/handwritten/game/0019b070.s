/* FUN_0019b070, 128 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vu_random_vector
math_vu_random_vector:
	lui $t3, %hi(D_00361970)
	addiu $t3, $t3, %lo(D_00361970)
	lui $t4, 0x41c6
	lw $t5, 0x0($t3)
	ori $t4, $t4, 0x4e6d
	mult $t5, $t5, $t4
	addiu $t5, $t5, 0x3039
	dsll32 $t5, $t5, 0x1
	dsrl32 $t5, $t5, 0x1
	mult $t6, $t5, $t4
	addiu $t6, $t6, 0x3039
	dsll32 $t6, $t6, 0x1
	dsrl32 $t6, $t6, 0x1
	mult $t7, $t6, $t4
	lui $t4, 0x3f80
	addiu $t7, $t7, 0x3039
	srl $t5, $t5, 0x8
	dsll32 $t7, $t7, 0x1
	srl $t6, $t6, 0x8
	dsrl32 $t7, $t7, 0x1
	or $t5, $t5, $t4
	sw $t7, 0x0($t3)
	or $t6, $t6, $t4
	srl $t7, $t7, 0x8
	qmtc2 $t5, $vf4
	qmtc2 $t6, $vf5
	or $t7, $t7, $t4
	vaddx.y $vf4, $vf0, $vf5x
	qmtc2 $t7, $vf5
	vaddx.z $vf4, $vf0, $vf5x
	jr $ra
	 vsubw.xyz $vf4, $vf4, $vf0w
