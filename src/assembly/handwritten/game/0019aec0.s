/* FUN_0019aec0, 56 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_matrix_rotate_y
math_matrix_rotate_y:
	por $t5, $zero, $ra
	jal math_vu_cos_sin
	 vsub.xyzw $vf6, $vf6, $vf6
	vmove.xyzw $vf7, $vf6
	vmove.xyzw $vf8, $vf6
	vaddw.y $vf7, $vf0, $vf0w
	vmove.xyzw $vf9, $vf0
	vsuby.z $vf6, $vf0, $vf4y
	vaddx.x $vf6, $vf0, $vf4x
	vaddy.x $vf8, $vf0, $vf4y
	jal math_vu_transform_matrix
	 vaddx.z $vf8, $vf0, $vf4x
	jr $t5
	 nop
