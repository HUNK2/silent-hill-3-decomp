/* FUN_0019af00, 48 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_matrix_rotate_z
math_matrix_rotate_z:
	por $t5, $zero, $ra
	jal math_vu_cos_sin
	 vsub.xyzw $vf6, $vf6, $vf6
	vmove.xyzw $vf7, $vf6
	vmr32.xyzw $vf8, $vf0
	vmove.xyzw $vf9, $vf0
	vadd.xy $vf6, $vf0, $vf4
	vsuby.x $vf7, $vf0, $vf4y
	jal math_vu_transform_matrix
	 vaddx.y $vf7, $vf0, $vf4x
	jr $t5
	 nop
