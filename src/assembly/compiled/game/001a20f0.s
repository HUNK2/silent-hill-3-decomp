/* FUN_001a20f0, 632 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl collision_body_test_wall_polygon
collision_body_test_wall_polygon:
	addiu $sp, $sp, -0xd0
	sd $ra, 0x30($sp)
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	daddu $s2, $a0, $zero
	sq $s0, 0x0($sp)
	daddu $s1, $a1, $zero
	daddu $s0, $a2, $zero
	sw $zero, 0x0($a0)
	addiu $v1, $s0, 0x10
	addiu $v0, $s1, 0x30
	addiu $a0, $sp, 0x90
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($v0)
	vsub.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a0)
	addiu $a1, $sp, 0x80
	jal collision_polygon_plane
	 daddu $a0, $s1, $zero
	addiu $a0, $sp, 0x80
	addiu $v1, $sp, 0x90
	lwc1 $f1, 0x0($a0)
	lwc1 $f8, 0x0($v1)
	lwc1 $f9, 0x4($a0)
	lwc1 $f10, 0x4($v1)
	mula.s $f1, $f8
	lwc1 $f1, 0x8($a0)
	lwc1 $f8, 0x8($v1)
	madda.s $f9, $f10
	madd.s $f1, $f1, $f8
	mtc1 $zero, $f0
	nop
	c.lt.s $f1, $f0
	nop
	bc1t .L001a2350
	 addiu $a0, $sp, 0x40
	addiu $a1, $s1, 0x10
	addiu $a2, $s1, 0x30
	jal collision_edge_cylinder_test
	 addiu $a3, $s0, 0x10
	addiu $v1, $zero, 0x1
	bne $v0, $v1, .L001a2350
	 addiu $v1, $sp, 0xb0
	lq $t7, 0x10($s1)
	sq $t7, 0x0($v1)
	addiu $a0, $sp, 0xc0
	lq $t7, 0x30($s1)
	sq $t7, 0x0($a0)
	addiu $a1, $sp, 0xa0
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($a0)
	vsub.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a1)
	addiu $a2, $sp, 0x90
	mtc1 $zero, $f0
	sw $zero, 0xa4($sp)
	sw $zero, 0x94($sp)
	lwc1 $f1, 0x0($a1)
	lwc1 $f8, 0x0($a2)
	lwc1 $f9, 0x4($a1)
	lwc1 $f10, 0x4($a2)
	mula.s $f1, $f8
	lwc1 $f1, 0x8($a1)
	lwc1 $f8, 0x8($a2)
	madda.s $f9, $f10
	madd.s $f1, $f1, $f8
	lqc2 $vf4, 0x0($a0)
	lqc2 $vf5, 0x0($v1)
	vsub.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a1)
	addiu $a0, $s0, 0x10
	lqc2 $vf4, 0x0($a0)
	lqc2 $vf5, 0x0($v1)
	vsub.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a2)
	sw $zero, 0xa4($sp)
	sw $zero, 0x94($sp)
	lwc1 $f2, 0x0($a1)
	lwc1 $f8, 0x0($a2)
	lwc1 $f9, 0x4($a1)
	lwc1 $f10, 0x4($a2)
	mula.s $f2, $f8
	lwc1 $f2, 0x8($a1)
	lwc1 $f8, 0x8($a2)
	madda.s $f9, $f10
	madd.s $f2, $f2, $f8
	c.lt.s $f1, $f0
	nop
	bc1f .L001a2268
	 nop
	c.lt.s $f2, $f0
	nop
	bc1f .L001a2294
	 addiu $v1, $s0, 0x10
.L001a2268:
	mtc1 $zero, $f0
	nop
	c.lt.s $f1, $f0
	nop
	bc1t .L001a233c
	 addiu $v1, $zero, 0x1
	c.lt.s $f2, $f0
	nop
	bc1f .L001a2338
	 nop
	addiu $v1, $s0, 0x10
.L001a2294:
	addiu $a0, $sp, 0xb0
	addiu $a1, $sp, 0x60
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($a0)
	vsub.xyzw $vf5, $vf4, $vf5
	vmul.xyzw $vf6, $vf5, $vf5
	vaddz.x $vf6, $vf6, $vf6z
	qmfc2 $t0, $vf6
	mtc1 $t0, $f0
	lqc2 $vf7, 0x10($a0)
	vsub.xyzw $vf7, $vf4, $vf7
	vmul.xyzw $vf8, $vf7, $vf7
	vaddz.x $vf8, $vf8, $vf8z
	qmfc2 $t0, $vf8
	mtc1 $t0, $f1
	c.lt.s $f0, $f1
	nop
	bc1t .L001a22f0
	 nop
	vadd.xz $vf5, $vf0, $vf7
	vsqrt Q, $vf8x
	b .L001a22fc
	 nop
.L001a22f0:
	nop
	nop
	vsqrt Q, $vf6x
.L001a22fc:
	lqc2 $vf6, 0x10($v1)
	vaddw.w $vf6, $vf0, $vf6w
	vaddw.x $vf6, $vf0, $vf6w
	vwaitq
	vsubq.x $vf6, $vf6, Q
	vaddq.x $vf4, $vf0, Q
	vdiv Q, $vf6x, $vf4x
	vmove.yw $vf5, $vf0
	vwaitq
	vmulq.xz $vf5, $vf5, Q
	vnop
	sqc2 $vf5, 0x0($a1)
	addiu $v1, $zero, 0x2
	b .L001a2340
	 sw $v1, 0x0($s2)
.L001a2338:
	addiu $v1, $zero, 0x1
.L001a233c:
	sw $v1, 0x0($s2)
.L001a2340:
	sw $s1, 0x30($s2)
	addiu $v1, $sp, 0x60
	lq $t7, 0x0($v1)
	sq $t7, 0x20($s2)
.L001a2350:
	ld $ra, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0xd0
