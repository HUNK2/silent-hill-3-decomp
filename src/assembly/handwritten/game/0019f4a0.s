/* FUN_0019f4a0, 392 bytes.
   Kept as assembly: handwritten collision kernel; VU operations throughout.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl collision_sphere_cylinder_test
collision_sphere_cylinder_test:
	addiu $v0, $a0, 0x20
	addiu $v1, $a0, 0x10
	sw $zero, 0x0($a0)
	lwc1 $f1, 0x4($a1)
	lwc1 $f2, 0xc($a1)
	add.s $f4, $f1, $f2
	lwc1 $f3, 0x14($a2)
	c.lt.s $f4, $f3
	bc1t .L0019f620
	 sub.s $f4, $f1, $f2
	lwc1 $f2, 0x4($a2)
	c.lt.s $f2, $f4
	bc1t .L0019f620
	 sub.s $f0, $f0, $f0
	lqc2 $vf1, 0x0($a1)
	lqc2 $vf2, 0x0($a2)
	lqc2 $vf3, 0x10($a2)
	vsub.xz $vf4, $vf2, $vf1
	vadd.w $vf5, $vf3, $vf1
	vnop
	vnop
	vmul.xz $vf6, $vf4, $vf4
	vaddw.x $vf5, $vf0, $vf5w
	vnop
	vnop
	vaddz.x $vf6, $vf6, $vf6z
	vmul.x $vf7, $vf5, $vf5
	vnop
	vnop
	qmfc2 $t0, $vf6
	mtc1 $t0, $f4
	qmfc2 $t0, $vf7
	mtc1 $t0, $f5
	c.lt.s $f5, $f4
	bc1t .L0019f620
	 vnop
	vsqrt Q, $vf6x
	c.lt.s $f2, $f1
	bc1t .L0019f558
	 c.lt.s $f1, $f3
	bc1t .L0019f560
	 vnop
	sub.s $f1, $f1, $f1
	vwaitq
	j .L0019f5c0
	 vaddq.x $vf6, $vf0, Q
.L0019f558:
	j .L0019f568
	 sub.s $f1, $f2, $f1
.L0019f560:
	j .L0019f568
	 sub.s $f1, $f3, $f1
.L0019f568:
	vwaitq
	vaddq.x $vf6, $vf0, Q
	vaddw.x $vf8, $vf0, $vf1w
	mfc1 $t0, $f1
	qmtc2 $t0, $vf9
	vnop
	vmula.x ACC, $vf8, $vf8
	vmsub.x $vf8, $vf9, $vf9
	vnop
	vnop
	vnop
	vsqrt Q, $vf8x
	vnop
	vnop
	vaddw.x $vf5, $vf0, $vf3w
	vnop
	vnop
	vwaitq
	vaddq.x $vf5, $vf5, Q
	vnop
	vnop
	vnop
.L0019f5c0:
	vnop
	vsub.x $vf5, $vf5, $vf6
	vdiv Q, $vf0w, $vf6x
	vaddw.x $vf8, $vf0, $vf1w
	vsub.w $vf1, $vf1, $vf1
	qmfc2 $t0, $vf5
	mtc1 $t0, $f1
	c.lt.s $f1, $f0
	bc1t .L0019f620
	 vwaitq
	vmulq.x $vf5, $vf5, Q
	vmulq.x $vf8, $vf8, Q
	vsub.yw $vf2, $vf2, $vf2
	vadda.xyz ACC, $vf1, $vf0
	vsub.x $vf5, $vf0, $vf5
	vmaddx.xz $vf1, $vf4, $vf8x
	vmulx.xz $vf2, $vf4, $vf5x
	vnop
	vnop
	vaddx.y $vf1, $vf1, $vf9x
	addi $t0, $zero, 0x1
	sw $t0, 0x0($a0)
	sqc2 $vf2, 0x0($v0)
	sqc2 $vf1, 0x0($v1)
.L0019f620:
	jr $ra
	 lw $v0, 0x0($a0)
