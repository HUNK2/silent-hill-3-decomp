/* FUN_00334af0, 88 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_angles_to_matrix
math_angles_to_matrix:
	addiu $sp, $sp, -0x10
	sd $ra, 0x0($sp)
	jal math_vu_sin_cos_xyz
	 lqc2 $vf26, 0x0($a1)
	jal math_vu_rotation_x
	 nop
	jal math_vu_rotation_save
	 nop
	jal math_vu_rotation_y
	 nop
	jal math_vu_rotation_multiply
	 nop
	jal math_vu_rotation_z
	 nop
	jal math_vu_rotation_multiply
	 nop
	sqc2 $vf20, 0x0($a0)
	sqc2 $vf21, 0x10($a0)
	sqc2 $vf22, 0x20($a0)
	ld $ra, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x10
