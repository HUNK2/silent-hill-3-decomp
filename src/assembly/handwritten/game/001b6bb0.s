/* FUN_001b6bb0, 108 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_normalize_angle
math_normalize_angle:
	mtc1 $zero, $f3
	lui $t0, %hi(D_00362870)
	addiu $t0, $t0, %lo(D_00362870)
	lwc1 $f1, 0x0($t0)
	lqc2 $vf2, 0x0($t0)
	c.lt.s $f1, $f12
	bc1t .L001b6bdc
	 lwc1 $f2, 0x4($t0)
	c.lt.s $f12, $f2
	bc1f .L001b6c10
	 vaddy.x $vf2, $vf0, $vf2y
.L001b6bdc:
	mfc1 $t1, $f12
	qmtc2 $t1, $vf1
	vaddx.x $vf3, $vf1, $vf2x
	sub.s $f0, $f0, $f0
	vmulw.x $vf3, $vf3, $vf2w
	vftoi0.xyzw $vf3, $vf3
	vitof0.xyzw $vf3, $vf3
	adda.s $f12, $f0
	lwc1 $f2, 0x8($t0)
	qmfc2 $t1, $vf3
	mtc1 $t1, $f1
	j .L001b6c14
	 msub.s $f3, $f1, $f2
.L001b6c10:
	mov.s $f3, $f12
.L001b6c14:
	jr $ra
	 mov.s $f0, $f3
