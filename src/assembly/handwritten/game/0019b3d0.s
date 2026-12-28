/* FUN_0019b3d0, 120 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_matrix_multiply
math_matrix_multiply:
	lqc2 $vf1, 0x0($a1)
	lqc2 $vf2, 0x10($a1)
	lqc2 $vf3, 0x20($a1)
	lqc2 $vf4, 0x30($a1)
	lqc2 $vf5, 0x0($a2)
	vmulax.xyzw ACC, $vf1, $vf5x
	vmadday.xyzw ACC, $vf2, $vf5y
	vmaddaz.xyzw ACC, $vf3, $vf5z
	vmaddw.xyzw $vf5, $vf4, $vf5w
	lqc2 $vf6, 0x10($a2)
	vmulax.xyzw ACC, $vf1, $vf6x
	vmadday.xyzw ACC, $vf2, $vf6y
	vmaddaz.xyzw ACC, $vf3, $vf6z
	vmaddw.xyzw $vf6, $vf4, $vf6w
	lqc2 $vf7, 0x20($a2)
	vmulax.xyzw ACC, $vf1, $vf7x
	vmadday.xyzw ACC, $vf2, $vf7y
	vmaddaz.xyzw ACC, $vf3, $vf7z
	vmaddw.xyzw $vf7, $vf4, $vf7w
	lqc2 $vf8, 0x30($a2)
	vmulax.xyzw ACC, $vf1, $vf8x
	vmadday.xyzw ACC, $vf2, $vf8y
	vmaddaz.xyzw ACC, $vf3, $vf8z
	vmaddw.xyzw $vf8, $vf4, $vf8w
	sqc2 $vf5, 0x0($a0)
	sqc2 $vf6, 0x10($a0)
	sqc2 $vf7, 0x20($a0)
	sqc2 $vf8, 0x30($a0)
	jr $ra
	 nop
