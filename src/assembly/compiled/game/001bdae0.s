/* FUN_001bdae0, 720 bytes.
   Kept as assembly: compiled code without an exact C source yet.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl camera_get_base_angles
camera_get_base_angles:
	addiu $sp, $sp, -96
	sd $ra, 64($sp)
	addiu $a3, $sp, 80
	sq $s1, 48($sp)
	sq $s0, 32($sp)
	daddu $s1, $a0, $zero
	swc1 $f25, 20($sp)
	daddu $s0, $a2, $zero
	swc1 $f24, 16($sp)
	addiu $a0, $s0, 192
	swc1 $f23, 12($sp)
	addiu $v1, $s0, 112
	swc1 $f22, 8($sp)
	swc1 $f21, 4($sp)
	swc1 $f20, 0($sp)
	lqc2 $vf4, 0($a0)
	lqc2 $vf5, 0($v1)
	vsub.xyz $vf4, $vf4, $vf5
	sqc2 $vf4, 0($a3)
	lw $v1, 8($a2)
	andi $v1, $v1, 0x2
	beqz $v1, .L001bdb44
	sltiu $at, $a1, 16
	b .L001bdd84
	sq $zero, 0($s1)
.L001bdb44:
	beqz $at, .L001bdb64
	lui $a0, %hi(D_003bf8f0)
	sll $v1, $a1, 0x2
	addiu $a0, $a0, %lo(D_003bf8f0)
	addu $v1, $v1, $a0
	lw $v1, 0($v1)
	jr $v1
	nop
.L001bdb64:
	b .L001bdd84
	sq $zero, 0($s1)
	lwc1 $f12, 0($a3)
	lwc1 $f8, 8($a3)
	mula.s $f12, $f12
	madd.s $f12, $f8, $f8
	sqrt.s $f12, $f12
	lwc1 $f0, 84($sp)
	nop
	nop
	jal math_atan2_xy
	neg.s $f13, $f0
	mov.s $f20, $f0
	jal math_vector_heading
	addiu $a0, $sp, 80
	lw $v0, 22048($s0)
	mov.s $f22, $f0
	lwc1 $f23, 112($v0)
	lwc1 $f24, 116($v0)
	jal math_wrap_angle
	sub.s $f12, $f0, $f23
	sub.s $f12, $f22, $f24
	jal math_wrap_angle
	mov.s $f25, $f0
	mtc1 $zero, $f21
	nop
	c.lt.s $f25, $f21
	nop
	bc1t .L001bdbf4
	nop
	c.le.s $f0, $f21
	nop
	bc1f .L001bdbf4
	nop
	b .L001bdc14
	lw $v0, 8($s0)
.L001bdbf4:
	abs.s $f25, $f25
	abs.s $f0, $f0
	c.lt.s $f25, $f0
	nop
	bc1f .L001bdc10
	mov.s $f22, $f24
	mov.s $f22, $f23
.L001bdc10:
	lw $v0, 8($s0)
.L001bdc14:
	andi $v0, $v0, 0x8
	beqz $v0, .L001bdc28
	nop
	b .L001bdccc
	nop
.L001bdc28:
	lwc1 $f1, 464($s0)
	nop
	lui $t5, 0x7f80
	mfc1 $t7, $f1
	lui $t6, 0x3780
	and $t7, $t7, $t5
	slt $t7, $t7, $t6
	bnezl $t7, .L001bdc4c
	mtc1 $zero, $f1
.L001bdc4c:
	mtc1 $zero, $f0
	nop
	c.eq.s $f1, $f0
	nop
	bc1t .L001bdcc4
	lui $v0, 0x3fa7
	ori $v0, $v0, 0x8d36
	mtc1 $v0, $f0
	abs.s $f1, $f20
	c.lt.s $f1, $f0
	nop
	bc1f .L001bdcc4
	nop
	lwc1 $f0, 340($s0)
	jal math_wrap_angle
	sub.s $f12, $f22, $f0
	jal frame_get_seconds
	mov.s $f22, $f0
	lui $v0, 0x4006
	ori $v0, $v0, 0xa92
	mtc1 $v0, $f1
	nop
	mul.s $f0, $f1, $f0
	neg.s $f1, $f0
	max.s $f22, $f22, $f1
	nop
	min.s $f22, $f22, $f0
	lwc1 $f0, 340($s0)
	b .L001bdccc
	add.s $f22, $f22, $f0
.L001bdcc4:
	lwc1 $f22, 340($s0)
	nop
.L001bdccc:
	mtc1 $zero, $f0
	nop
	c.lt.s $f20, $f0
	nop
	bc1f .L001bdcf4
	mov.s $f1, $f20
	lui $v0, 0xbf80
	mtc1 $v0, $f0
	nop
	mul.s $f1, $f20, $f0
.L001bdcf4:
	lui $v0, 0x4580
	lui $a0, %hi(D_003628b0)
	mtc1 $v0, $f0
	addiu $a0, $a0, %lo(D_003628b0)
	addiu $a1, $zero, 5
	daddu $a3, $zero, $zero
	mul.s $f0, $f0, $f1
	cvt.w.s $f0, $f0
	mfc1 $a2, $f0
	jal math_interpolate_table
	addiu $t0, $zero, 6433
	mtc1 $v0, $f1
	lui $v1, 0x4580
	mtc1 $v1, $f0
	nop
	cvt.s.w $f1, $f1
	lui $v1, 0x3fc9
	ori $v1, $v1, 0xfdb
	div.s $f1, $f1, $f0
	mtc1 $v1, $f0
	nop
	max.s $f1, $f1, $f21
	nop
	min.s $f1, $f1, $f0
	mtc1 $zero, $f0
	nop
	c.lt.s $f20, $f0
	nop
	bc1f .L001bdd78
	lui $v1, 0xbf80
	mtc1 $v1, $f0
	nop
	mul.s $f1, $f1, $f0
.L001bdd78:
	sqc2 $vf0, 0($s1)
	swc1 $f1, 0($s1)
	swc1 $f22, 4($s1)
.L001bdd84:
	ld $ra, 64($sp)
	lwc1 $f25, 20($sp)
	lq $s1, 48($sp)
	lwc1 $f24, 16($sp)
	lq $s0, 32($sp)
	lwc1 $f23, 12($sp)
	lwc1 $f22, 8($sp)
	lwc1 $f21, 4($sp)
	lwc1 $f20, 0($sp)
	jr $ra
	addiu $sp, $sp, 96
