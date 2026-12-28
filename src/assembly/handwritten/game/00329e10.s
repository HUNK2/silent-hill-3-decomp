/* FUN_00329e10, 44 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_quaternion_dot
math_quaternion_dot:
	lqc2 $vf4, 0x0($a0)
	lqc2 $vf5, 0x0($a1)
	vmul.xyzw $vf5, $vf4, $vf5
	vaddax.w ACC, $vf5, $vf5x
	vmadday.w ACC, $vf0, $vf5y
	vmaddz.w $vf5, $vf0, $vf5z
	vaddw.x $vf6, $vf0, $vf5w
	qmfc2 $v0, $vf6
	mtc1 $v0, $f0
	jr $ra
	 nop
