/* FUN_00334a70, 36 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vu_rotation_x
math_vu_rotation_x:
	vsub.xyzw $vf16, $vf0, $vf0
	vsub.xyzw $vf17, $vf0, $vf0
	vsub.xyzw $vf18, $vf0, $vf0
	vaddw.x $vf16, $vf0, $vf0w
	vaddx.y $vf17, $vf0, $vf25x
	vaddx.z $vf17, $vf0, $vf24x
	vsubx.y $vf18, $vf0, $vf24x
	jr $ra
	 vaddx.z $vf18, $vf0, $vf25x
