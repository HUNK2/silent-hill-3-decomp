/* FUN_0019ae50, 44 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_rotate_vector_y
math_rotate_vector_y:
	por $t5, $zero, $ra
	jal math_vu_cos_sin
	 lqc2 $vf7, 0x0($a1)
	vadd.x $vf5, $vf0, $vf4
	vsuby.z $vf5, $vf0, $vf4y
	vaddy.x $vf6, $vf0, $vf4y
	vaddx.z $vf6, $vf0, $vf4x
	vmulax.xz ACC, $vf5, $vf7x
	vmaddz.xz $vf7, $vf6, $vf7z
	jr $t5
	 sqc2 $vf7, 0x0($a0)
