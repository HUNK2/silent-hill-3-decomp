/* FUN_0019b040, 40 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_random_vector
math_random_vector:
	por $t2, $zero, $ra
	jal math_vu_random_vector
	 vsub.w $vf6, $vf6, $vf6
	vadd.xyz $vf4, $vf4, $vf4
	mfc1 $t7, $f12
	vsubw.xyz $vf4, $vf4, $vf0w
	qmtc2 $t7, $vf5
	vmulx.xyz $vf6, $vf4, $vf5x
	jr $t2
	 sqc2 $vf6, 0x0($a0)
