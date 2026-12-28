/* FUN_001eb350, 1936 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_load_colliders
fog_particles_load_colliders:
	addiu $sp, $sp, -0xd0
	lui $a0, 0x7000
	sd $ra, 0xa0($sp)
	ori $v1, $a0, 0x3fa0
	sq $s8, 0x90($sp)
	lui $at, %hi(D_01f1a20c)
	sq $s7, 0x80($sp)
	sq $s6, 0x70($sp)
	sq $s5, 0x60($sp)
	sq $s4, 0x50($sp)
	ori $s5, $a0, 0x3fc0
	sq $s3, 0x40($sp)
	sq $s2, 0x30($sp)
	sq $s1, 0x20($sp)
	sq $s0, 0x10($sp)
	swc1 $f22, 0x8($sp)
	swc1 $f21, 0x4($sp)
	swc1 $f20, 0x0($sp)
	sw $v1, 0xc0($sp)
	lw $v1, %lo(D_01f1a20c)($at)
	sw $v1, 0xb0($sp)
	lw $v1, 0xb0($sp)
	beq $v1, $zero, .L001ebaa4
	 ori $s3, $a0, 0x3fb0
	lui $v0, %hi(fog_particles_focus_position)
	addiu $v0, $v0, %lo(fog_particles_focus_position)
	lq $t7, 0x0($v0)
	lw $v0, 0xc0($sp)
	sq $t7, 0x0($v0)
	lui $v1, %hi(D_01f1a150)
	lui $v0, 0x4248
	addiu $v1, $v1, %lo(D_01f1a150)
	mtc1 $v0, $f0
	lw $v0, 0xc0($sp)
	lwc1 $f20, 0x0($v0)
	lwc1 $f21, 0x8($v0)
	div.s $f1, $f20, $f0
	div.s $f0, $f21, $f0
	cvt.w.s $f1, $f1
	cvt.w.s $f0, $f0
	mfc1 $s6, $f1
	mfc1 $s4, $f0
	lq $t7, 0x0($v0)
	jal fog_particles_clear_walls
	 sq $t7, 0x0($v1)
	lui $at, %hi(fog_particles_body_count)
	lui $v1, %hi(fog_particles_state)
	lh $s1, %lo(fog_particles_body_count)($at)
	lui $a1, %hi(fog_particles_bodies)
	addiu $v1, $v1, %lo(fog_particles_state)
	addiu $a1, $a1, %lo(fog_particles_bodies)
	daddu $s0, $zero, $zero
	sll $a0, $s1, 0x1
	lui $at, 0x1
	addu $a0, $a0, $s1
	ori $at, $at, 0x3d80
	sll $a0, $a0, 0x4
	addu $v1, $v1, $a0
	b .L001eb480
	 addu $a0, $v1, $at
.L001eb440:
	ld $v1, 0x28($a1)
	sltiu $v1, $v1, 0x64
	bne $v1, $zero, .L001eb478
	 nop
	addiu $a0, $a0, -0x30
	beq $a0, $a1, .L001eb480
	 addiu $s1, $s1, -0x1
	lq $t0, 0x0($a0)
	lq $t1, 0x10($a0)
	lq $t2, 0x20($a0)
	sq $t0, 0x0($a1)
	sq $t1, 0x10($a1)
	b .L001eb480
	 sq $t2, 0x20($a1)
.L001eb478:
	addiu $a1, $a1, 0x30
	addiu $s0, $s0, 0x1
.L001eb480:
	slt $v1, $s0, $s1
	bne $v1, $zero, .L001eb440
	 nop
	lw $v1, 0xb0($sp)
	lui $at, %hi(fog_particles_body_count)
	sh $s1, %lo(fog_particles_body_count)($at)
	addiu $s7, $zero, 0x64
	daddu $s0, $zero, $zero
	lhu $s1, 0x0($v1)
	b .L001eb660
	 addiu $s2, $v1, 0xc
.L001eb4ac:
	lh $v1, 0x0($s2)
	subu $v1, $v1, $s6
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	bne $at, $zero, .L001eb4ec
	 nop
	lh $v1, 0x4($s2)
	subu $v1, $v1, $s4
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	beq $at, $zero, .L001eb530
	 nop
.L001eb4ec:
	nop
	lh $v1, 0x6($s2)
	subu $v1, $v1, $s6
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	bne $at, $zero, .L001eb658
	 nop
	lh $v1, 0xa($s2)
	subu $v1, $v1, $s4
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	bne $at, $zero, .L001eb658
	 nop
.L001eb530:
	lh $v1, 0x0($s2)
	lui $v0, 0x4248
	mtc1 $v0, $f1
	mtc1 $v1, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x20($s5)
	swc1 $f0, 0x0($s5)
	lh $v0, 0x4($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x28($s5)
	swc1 $f0, 0x8($s5)
	lh $v0, 0x6($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x30($s5)
	swc1 $f0, 0x10($s5)
	lh $v0, 0xa($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x38($s5)
	swc1 $f0, 0x18($s5)
	lh $v0, 0x2($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x14($s5)
	swc1 $f0, 0x4($s5)
	lh $v0, 0x8($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x34($s5)
	swc1 $f0, 0x24($s5)
	mfc1 $t7, $f1
	lqc2 $vf4, 0x0($s5)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($s5)
	addiu $v0, $s5, 0x10
	mfc1 $t7, $f1
	lqc2 $vf4, 0x0($v0)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($v0)
	addiu $v0, $s5, 0x20
	mfc1 $t7, $f1
	lqc2 $vf4, 0x0($v0)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($v0)
	addiu $v0, $s5, 0x30
	mfc1 $t7, $f1
	lqc2 $vf4, 0x0($v0)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($v0)
	lui $at, %hi(fog_particles_wall_count)
	daddu $a0, $s5, $zero
	lh $v1, %lo(fog_particles_wall_count)($at)
	lui $v0, %hi(fog_particles_state)
	addiu $v0, $v0, %lo(fog_particles_state)
	sll $v1, $v1, 0x6
	lui $at, 0x1
	addu $v0, $v0, $v1
	ori $at, $at, 0xe80
	jal fog_particles_add_wall
	 addu $s8, $v0, $at
	sw $zero, 0xc($s8)
	sw $s2, 0x1c($s8)
.L001eb658:
	addiu $s0, $s0, 0x1
	addiu $s2, $s2, 0xc
.L001eb660:
	slt $v1, $s0, $s1
	bne $v1, $zero, .L001eb4ac
	 nop
	lw $v1, 0xb0($sp)
	lhu $s1, 0x2($v1)
	b .L001eb918
	 daddu $s0, $zero, $zero
.L001eb67c:
	lh $v1, 0x0($s2)
	subu $v1, $v1, $s6
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	bne $at, $zero, .L001eb6bc
	 nop
	lh $v1, 0x4($s2)
	subu $v1, $v1, $s4
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	beq $at, $zero, .L001eb780
	 nop
.L001eb6bc:
	nop
	lh $v1, 0x6($s2)
	subu $v1, $v1, $s6
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	bne $at, $zero, .L001eb700
	 nop
	lh $v1, 0xa($s2)
	subu $v1, $v1, $s4
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	beq $at, $zero, .L001eb780
	 nop
.L001eb700:
	lh $v1, 0xc($s2)
	subu $v1, $v1, $s6
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	bne $at, $zero, .L001eb740
	 nop
	lh $v1, 0x10($s2)
	subu $v1, $v1, $s4
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	beq $at, $zero, .L001eb780
	 nop
.L001eb740:
	lh $v1, 0x12($s2)
	subu $v1, $v1, $s6
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	bne $at, $zero, .L001eb90c
	 nop
	lh $v1, 0x16($s2)
	subu $v1, $v1, $s4
	slt $t7, $v1, $zero
	sub $t6, $zero, $v1
	movn $v1, $t6, $t7
	slt $at, $s7, $v1
	bne $at, $zero, .L001eb90c
	 nop
.L001eb780:
	lh $v1, 0x0($s2)
	lui $v0, 0x4248
	mtc1 $v0, $f1
	mtc1 $v1, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x0($s5)
	lh $v0, 0x2($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x4($s5)
	lh $v0, 0x4($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x8($s5)
	lh $v0, 0x6($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x10($s5)
	lh $v0, 0x8($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x14($s5)
	lh $v0, 0xa($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x18($s5)
	lh $v0, 0xc($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x20($s5)
	lh $v0, 0xe($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x24($s5)
	lh $v0, 0x10($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x28($s5)
	lh $v0, 0x12($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x30($s5)
	lh $v0, 0x14($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x34($s5)
	lh $v0, 0x16($s2)
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	swc1 $f0, 0x38($s5)
	mfc1 $t7, $f1
	lqc2 $vf4, 0x0($s5)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($s5)
	addiu $v0, $s5, 0x10
	mfc1 $t7, $f1
	lqc2 $vf4, 0x0($v0)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($v0)
	addiu $v0, $s5, 0x20
	mfc1 $t7, $f1
	lqc2 $vf4, 0x0($v0)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($v0)
	addiu $v0, $s5, 0x30
	mfc1 $t7, $f1
	lqc2 $vf4, 0x0($v0)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($v0)
	lui $at, %hi(fog_particles_wall_count)
	daddu $a0, $s5, $zero
	lh $v1, %lo(fog_particles_wall_count)($at)
	lui $v0, %hi(fog_particles_state)
	addiu $v0, $v0, %lo(fog_particles_state)
	sll $v1, $v1, 0x6
	lui $at, 0x1
	addu $v0, $v0, $v1
	ori $at, $at, 0xe80
	jal fog_particles_add_wall
	 addu $s8, $v0, $at
	addiu $v1, $zero, 0x1
	sw $v1, 0xc($s8)
	sw $s2, 0x1c($s8)
.L001eb90c:
	nop
	addiu $s0, $s0, 0x1
	addiu $s2, $s2, 0x18
.L001eb918:
	slt $v1, $s0, $s1
	bne $v1, $zero, .L001eb67c
	 nop
	lw $v1, 0xc0($sp)
	lui $a0, 0x453b
	lwc1 $f20, 0x0($v1)
	lwc1 $f21, 0x8($v1)
	ori $v1, $a0, 0x8000
	mtc1 $v1, $f22
	lw $v1, 0xb0($sp)
	lhu $s1, 0x4($v1)
	b .L001eb9b8
	 daddu $s0, $zero, $zero
.L001eb94c:
	lwc1 $f1, 0x0($s2)
	sub.s $f0, $f1, $f20
	abs.s $f0, $f0
	c.le.s $f0, $f22
	nop
	bc1f .L001eb9b0
	 nop
	lwc1 $f0, 0x8($s2)
	sub.s $f0, $f0, $f21
	abs.s $f0, $f0
	c.le.s $f0, $f22
	nop
	bc1f .L001eb9b0
	 nop
	swc1 $f1, 0x0($s3)
	addiu $v0, $s0, 0x64
	lwc1 $f0, 0x4($s2)
	dsll32 $a0, $v0, 0x0
	dsra32 $a0, $a0, 0x0
	swc1 $f0, 0x4($s3)
	lwc1 $f0, 0x8($s2)
	swc1 $f0, 0x8($s3)
	lwc1 $f12, 0xc($s2)
	jal fog_particles_set_sphere
	 daddu $a1, $s3, $zero
.L001eb9b0:
	addiu $s0, $s0, 0x1
	addiu $s2, $s2, 0x10
.L001eb9b8:
	slt $v1, $s0, $s1
	bne $v1, $zero, .L001eb94c
	 nop
	lw $v1, 0xb0($sp)
	lhu $s1, 0x6($v1)
	b .L001eba40
	 daddu $s0, $zero, $zero
.L001eb9d4:
	lwc1 $f1, 0x0($s2)
	sub.s $f0, $f1, $f20
	abs.s $f0, $f0
	c.le.s $f0, $f22
	nop
	bc1f .L001eba38
	 nop
	lwc1 $f0, 0x8($s2)
	sub.s $f0, $f0, $f21
	abs.s $f0, $f0
	c.le.s $f0, $f22
	nop
	bc1f .L001eba38
	 nop
	swc1 $f1, 0x0($s3)
	addiu $v0, $s0, 0x1f4
	lwc1 $f0, 0x4($s2)
	dsll32 $a0, $v0, 0x0
	dsra32 $a0, $a0, 0x0
	swc1 $f0, 0x4($s3)
	lwc1 $f0, 0x8($s2)
	swc1 $f0, 0x8($s3)
	lwc1 $f12, 0xc($s2)
	jal fog_particles_set_cylinder
	 daddu $a1, $s3, $zero
.L001eba38:
	addiu $s0, $s0, 0x1
	addiu $s2, $s2, 0x10
.L001eba40:
	slt $v1, $s0, $s1
	bne $v1, $zero, .L001eb9d4
	 lui $at, %hi(D_01f1a210)
	lw $v1, %lo(D_01f1a210)($at)
	bne $v1, $zero, .L001ebaa4
	 nop
	lw $v1, 0xb0($sp)
	lui $at, %hi(D_01f1a210)
	sw $s2, %lo(D_01f1a210)($at)
	addiu $a0, $zero, -0x4
	lui $at, %hi(D_01f1a210)
	lw $a1, %lo(D_01f1a210)($at)
	lhu $v1, 0x8($v1)
	lui $at, %hi(D_01f1a1f6)
	sh $v1, %lo(D_01f1a1f6)($at)
	lw $v1, 0xb0($sp)
	lui $at, %hi(D_01f1a214)
	lhu $a2, 0x8($v1)
	sll $v1, $a2, 0x2
	addu $v1, $v1, $a2
	sll $v1, $v1, 0x1
	addu $v1, $a1, $v1
	addiu $v1, $v1, 0x3
	and $v1, $v1, $a0
	sw $v1, %lo(D_01f1a214)($at)
.L001ebaa4:
	ld $ra, 0xa0($sp)
	lwc1 $f22, 0x8($sp)
	lq $s8, 0x90($sp)
	lwc1 $f21, 0x4($sp)
	lq $s7, 0x80($sp)
	lwc1 $f20, 0x0($sp)
	lq $s6, 0x70($sp)
	lq $s5, 0x60($sp)
	lq $s4, 0x50($sp)
	lq $s3, 0x40($sp)
	lq $s2, 0x30($sp)
	lq $s1, 0x20($sp)
	lq $s0, 0x10($sp)
	jr $ra
	 addiu $sp, $sp, 0xd0
