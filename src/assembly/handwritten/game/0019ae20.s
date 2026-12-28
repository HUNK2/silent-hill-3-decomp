/* FUN_0019ae20, 48 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_heading_to_scaled_vector
math_heading_to_scaled_vector:
	addiu $sp, $sp, -0x10
	por $t5, $zero, $ra
	jal math_vu_cos_sin
	 swc1 $f13, 0x0($sp)
	vaddx.z $vf4, $vf0, $vf4x
	lqc2 $vf5, 0x0($sp)
	vaddy.x $vf4, $vf0, $vf4y
	addiu $sp, $sp, 0x10
	vmulx.xz $vf4, $vf4, $vf5x
	vsub.yw $vf4, $vf0, $vf0
	jr $t5
	 sqc2 $vf4, 0x0($a0)
