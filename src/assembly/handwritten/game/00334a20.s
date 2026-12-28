/* FUN_00334a20, 32 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vu_rotation_z
math_vu_rotation_z:
	vsub.xyzw $vf16, $vf0, $vf0
	vsub.xyzw $vf17, $vf0, $vf0
	vmr32.xyzw $vf18, $vf0
	vaddz.x $vf16, $vf0, $vf25z
	vaddz.y $vf16, $vf0, $vf24z
	vsubz.x $vf17, $vf0, $vf24z
	jr $ra
	 vaddz.y $vf17, $vf0, $vf25z
