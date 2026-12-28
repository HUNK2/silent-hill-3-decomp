/* FUN_0019ae00, 32 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_heading_to_vector
math_heading_to_vector:
	por $t5, $zero, $ra
	jal math_vu_cos_sin
	 nop
	vaddx.z $vf4, $vf0, $vf4x
	vaddy.x $vf4, $vf0, $vf4y
	vsub.yw $vf4, $vf0, $vf0
	jr $t5
	 sqc2 $vf4, 0x0($a0)
