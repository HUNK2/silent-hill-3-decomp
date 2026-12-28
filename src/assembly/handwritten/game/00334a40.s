/* FUN_00334a40, 36 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vu_rotation_y
math_vu_rotation_y:
	vsub.xyzw $vf16, $vf0, $vf0
	vsub.xyzw $vf17, $vf0, $vf0
	vsub.xyzw $vf18, $vf0, $vf0
	vaddy.x $vf16, $vf0, $vf25y
	vsuby.z $vf16, $vf0, $vf24y
	vaddw.y $vf17, $vf0, $vf0w
	vaddy.x $vf18, $vf0, $vf24y
	jr $ra
	 vaddy.z $vf18, $vf0, $vf25y
