/* FUN_00329dc0, 76 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_quaternion_normalize
math_quaternion_normalize:
	lqc2 $vf4, 0x0($a0)
	vmul.xyzw $vf5, $vf4, $vf4
	vaddax.w ACC, $vf5, $vf5x
	vmadday.w ACC, $vf0, $vf5y
	vmaddz.w $vf5, $vf0, $vf5z
	vaddw.x $vf6, $vf0, $vf5w
	qmfc2 $t0, $vf6
	mtc1 $t0, $f1
	mtc1 $zero, $f0
	nop
	c.le.s $f1, $f0
	nop
	bc1tl .L00329e04
	 vmove.xyzw $vf7, $vf4
	vrsqrt Q, $vf0w, $vf5w
	vwaitq
	vmulq.xyzw $vf7, $vf4, Q
.L00329e04:
	jr $ra
	 sqc2 $vf7, 0x0($a1)
