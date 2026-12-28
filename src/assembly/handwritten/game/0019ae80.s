/* FUN_0019ae80, 56 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_matrix_rotate_x
math_matrix_rotate_x:
	por $t5, $zero, $ra
	jal math_vu_cos_sin
	 vsub.xyzw $vf6, $vf6, $vf6
	vmove.xyzw $vf7, $vf6
	vmove.xyzw $vf8, $vf6
	vaddw.x $vf6, $vf0, $vf0w
	vmove.xyzw $vf9, $vf0
	vaddy.z $vf7, $vf0, $vf4y
	vaddx.y $vf7, $vf0, $vf4x
	vsuby.y $vf8, $vf0, $vf4y
	jal math_vu_transform_matrix
	 vaddx.z $vf8, $vf0, $vf4x
	jr $t5
	 nop
