/* FUN_0013f210, 3008 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl skeleton_update_animation
skeleton_update_animation:
	addiu $sp, $sp, -0x50
	sd $ra, 0x40($sp)
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	sq $s0, 0x0($sp)
	daddu $s1, $a0, $zero
	jal frame_get_step
	 daddu $s0, $a1, $zero
	lb $v1, 0x30($s1)
	daddu $s2, $v0, $zero
	addi $v1, $v1, 0x1
	sltiu $at, $v1, 0x8
	beq $at, $zero, .L0013fdb4
	 lui $t3, 0x7000
	lui $a0, %hi(D_003bdb00)
	sll $v1, $v1, 0x2
	addiu $a0, $a0, %lo(D_003bdb00)
	addu $v1, $v1, $a0
	lw $v1, 0x0($v1)
	jr $v1
	 nop
	bne $s0, $zero, .L0013f288
	 addiu $a1, $zero, 0x1
	addiu $a1, $zero, 0x1
	daddu $a0, $s1, $zero
	jal skeleton_blend_pose
	 daddu $a2, $a1, $zero
	b .L0013fdb8
	 ld $ra, 0x40($sp)
.L0013f288:
	daddu $a0, $s1, $zero
	daddu $a2, $s0, $zero
	jal skeleton_blend_player_pose
	 daddu $a3, $a1, $zero
	b .L0013fdb4
	 nop
	lw $a1, 0x0($s1)
	jal skeleton_decode_old_key
	 lw $a0, 0x8($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_new_key
	 daddu $a0, $v0, $zero
	lhu $v1, 0x2e($s1)
	daddu $a0, $v0, $zero
	addiu $v0, $zero, 0x1
	addiu $v1, $v1, 0x1
	sh $v1, 0x2e($s1)
	sb $v0, 0x30($s1)
	sw $a0, 0x8($s1)
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	bne $s0, $zero, .L0013f2fc
	 addiu $a1, $zero, 0x1
	addiu $a1, $zero, 0x1
	daddu $a0, $s1, $zero
	jal skeleton_blend_pose
	 daddu $a2, $a1, $zero
	b .L0013fdb4
	 nop
.L0013f2fc:
	daddu $a0, $s1, $zero
	daddu $a2, $s0, $zero
	jal skeleton_blend_player_pose
	 daddu $a3, $a1, $zero
	b .L0013fdb4
	 nop
	lw $v0, 0x44($s1)
	lhu $a1, 0x2c($s1)
	lhu $a0, 0x2e($s1)
	lw $v1, 0x18($s1)
	lhu $s2, 0x6($v0)
	lhu $s3, 0x8($v0)
	dsll32 $a2, $a1, 0x10
	xor $a1, $a1, $a0
	dsra32 $a2, $a2, 0x10
	dsll32 $a0, $a0, 0x10
	sltiu $a1, $a1, 0x1
	dsra32 $a0, $a0, 0x10
	bgez $v1, .L0013f358
	 andi $v0, $v1, 0xfff
	beq $v0, $zero, .L0013f358
	 nop
	addiu $v0, $v0, -0x1000
.L0013f358:
	sw $v0, 0x1c($s1)
	lw $v1, 0x18($s1)
	dsll32 $v0, $a2, 0x10
	dsra32 $v0, $v0, 0x10
	sra $v1, $v1, 0xc
	addu $v1, $s2, $v1
	sh $v1, 0x2c($s1)
	lhu $v1, 0x2c($s1)
	beq $v1, $v0, .L0013f394
	 nop
	lb $v1, 0x30($s1)
	addiu $v0, $zero, -0x1
	beq $v1, $v0, .L0013f394
	 nop
	addiu $a1, $zero, 0x1
.L0013f394:
	beq $a1, $zero, .L0013f4bc
	 nop
	lh $v1, 0x2c($s1)
	addiu $v0, $zero, 0x1
	addiu $v1, $v1, 0x1
	sh $v1, 0x2e($s1)
	lw $v1, 0x44($s1)
	lbu $v1, 0xa($v1)
	bne $v1, $v0, .L0013f3d0
	 nop
	lhu $v0, 0x2c($s1)
	bne $v0, $s3, .L0013f3e4
	 dsll32 $v0, $a0, 0x10
	b .L0013f3e0
	 sh $s2, 0x2e($s1)
.L0013f3d0:
	lhu $v0, 0x2c($s1)
	bne $v0, $s3, .L0013f3e0
	 nop
	sh $v0, 0x2e($s1)
.L0013f3e0:
	dsll32 $v0, $a0, 0x10
.L0013f3e4:
	lhu $a0, 0x2c($s1)
	dsra32 $v0, $v0, 0x10
	bne $a0, $v0, .L0013f46c
	 nop
	b .L0013f438
	 lw $v0, 0x0($s1)
.L0013f3fc:
	lw $v1, 0xd4($v0)
	bne $v1, $zero, .L0013f430
	 nop
	lq $t7, 0xb0($v0)
	sq $t7, 0xc0($v0)
	lw $v1, 0x0($v0)
	beq $v1, $zero, .L0013f428
	 nop
	lw $v1, 0xd0($v0)
	beq $v1, $zero, .L0013f430
	 nop
.L0013f428:
	lq $t7, 0xa0($v0)
	sq $t7, 0x50($v0)
.L0013f430:
	lw $v0, 0x4($v0)
	nop
.L0013f438:
	bne $v0, $zero, .L0013f3fc
	 nop
	lhu $a0, 0x2e($s1)
	lw $v1, 0x14($s1)
	lw $v0, 0x4($s1)
	mult $v1, $v1, $a0
	addu $v0, $v0, $v1
	sw $v0, 0x8($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_new_key
	 lw $a0, 0x8($s1)
	b .L0013f4b4
	 daddu $a0, $s1, $zero
.L0013f46c:
	lw $v1, 0x14($s1)
	lw $v0, 0x4($s1)
	mult $v1, $v1, $a0
	addu $v0, $v0, $v1
	sw $v0, 0x8($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_old_key
	 lw $a0, 0x8($s1)
	lhu $a0, 0x2e($s1)
	lw $v1, 0x14($s1)
	lw $v0, 0x4($s1)
	mult $v1, $v1, $a0
	addu $v0, $v0, $v1
	sw $v0, 0x8($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_new_key
	 lw $a0, 0x8($s1)
	daddu $a0, $s1, $zero
.L0013f4b4:
	jal skeleton_align_key_rotations
	 nop
.L0013f4bc:
	bne $s0, $zero, .L0013f4dc
	 addiu $a1, $zero, 0x1
	addiu $a1, $zero, 0x1
	daddu $a0, $s1, $zero
	jal skeleton_blend_pose
	 daddu $a2, $a1, $zero
	b .L0013f4f0
	 daddu $a0, $s1, $zero
.L0013f4dc:
	daddu $a2, $s0, $zero
	daddu $a0, $s1, $zero
	jal skeleton_blend_player_pose
	 daddu $a3, $a1, $zero
	daddu $a0, $s1, $zero
.L0013f4f0:
	daddu $a1, $s2, $zero
	jal skeleton_advance_anim_time
	 daddu $a2, $s3, $zero
	b .L0013fdb4
	 nop
	jal player_get_animation_blend_speed
	 daddu $a0, $s0, $zero
	lh $v1, 0x26($s1)
	addu $v0, $v1, $v0
	mult $v0, $s2, $v0
	sh $v0, 0x2a($s1)
	lh $v1, 0x2a($s1)
	lw $v0, 0x20($s1)
	addu $v0, $v0, $v1
	sw $v0, 0x20($s1)
	lw $v0, 0x20($s1)
	slti $v0, $v0, 0x1000
	bne $v0, $zero, .L0013f5b8
	 nop
	lw $a0, 0x44($s1)
	lh $v0, 0x4($a0)
	bgez $v0, .L0013f564
	 nop
	lhu $v1, 0x8($a0)
	lhu $v0, 0x6($a0)
	subu $v0, $v1, $v0
	sll $v0, $v0, 0xc
	b .L0013f568
	 sw $v0, 0x18($s1)
.L0013f564:
	sw $zero, 0x18($s1)
.L0013f568:
	sh $zero, 0x26($s1)
	addiu $v0, $zero, 0x1
	sw $zero, 0x20($s1)
	daddu $a1, $s0, $zero
	lw $a2, 0x44($s1)
	daddu $a0, $s1, $zero
	lh $v1, 0x24($s1)
	lh $a2, 0x4($a2)
	addu $v1, $a2, $v1
	mult $v1, $s2, $v1
	sh $v1, 0x28($s1)
	sh $zero, 0x2a($s1)
	lhu $v1, 0x2e($s1)
	sh $v1, 0x2c($s1)
	lw $v1, 0x44($s1)
	sw $v1, 0x40($s1)
	jal skeleton_update_animation
	 sb $v0, 0x30($s1)
	b .L0013fdb4
	 nop
.L0013f5b8:
	bne $s0, $zero, .L0013f5d8
	 daddu $a0, $s1, $zero
	daddu $a0, $s1, $zero
	addiu $a1, $zero, 0x3
	jal skeleton_blend_pose
	 addiu $a2, $zero, 0x1
	b .L0013fdb4
	 nop
.L0013f5d8:
	daddu $a2, $s0, $zero
	addiu $a1, $zero, 0x3
	jal skeleton_blend_player_pose
	 addiu $a3, $zero, 0x1
	b .L0013fdb4
	 nop
	lw $v0, 0x40($s1)
	lh $v0, 0x4($v0)
	blez $v0, .L0013f828
	 nop
	lwc1 $f3, 0x1c($s1)
	lui $v0, 0x4580
	mtc1 $v0, $f2
	lwc1 $f1, 0x20($s1)
	mtc1 $zero, $f0
	cvt.s.w $f3, $f3
	div.s $f3, $f3, $f2
	c.eq.s $f0, $f3
	cvt.s.w $f0, $f1
	div.s $f1, $f0, $f2
	nop
	nop
	bc1t .L0013f720
	 nop
	lui $v1, 0x3f80
	lw $v0, 0x0($s1)
	mtc1 $v1, $f0
	b .L0013f718
	 sub.s $f0, $f0, $f3
.L0013f64c:
	lw $v1, 0xd4($v0)
	bne $v1, $zero, .L0013f70c
	 addiu $a0, $v0, 0xc0
	addiu $v1, $v0, 0xb0
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($a0)
	mfc1 $t0, $f3
	nop
	qmtc2 $t0, $vf6
	mfc1 $t0, $f0
	nop
	qmtc2 $t0, $vf7
	vmulax.xyzw ACC, $vf4, $vf6x
	vmaddx.xyzw $vf12, $vf5, $vf7x
	sqc2 $vf12, 0x0($a0)
	lqc2 $vf4, 0x0($a0)
	vmul.xyzw $vf5, $vf4, $vf4
	vaddy.x $vf5, $vf5, $vf5y
	vaddz.x $vf5, $vf5, $vf5z
	vaddw.x $vf5, $vf5, $vf5w
	vsqrt Q, $vf5x
	vwaitq
	vaddq.x $vf5, $vf0, Q
	vnop
	vnop
	vdiv Q, $vf0w, $vf5x
	vsub.xyzw $vf6, $vf0, $vf0
	vwaitq
	vmulq.xyzw $vf6, $vf4, Q
	sqc2 $vf6, 0x0($a0)
	lw $v1, 0x0($v0)
	beq $v1, $zero, .L0013f6dc
	 nop
	lw $v1, 0xd0($v0)
	beq $v1, $zero, .L0013f70c
	 nop
.L0013f6dc:
	nop
	addiu $a0, $v0, 0x50
	addiu $v1, $v0, 0xa0
	mfc1 $t7, $f3
	nop
	qmtc2 $t7, $vf6
	vsubx.w $vf6, $vf0, $vf6x
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($a0)
	vmulax.xyzw ACC, $vf4, $vf6x
	vmaddw.xyzw $vf4, $vf5, $vf6w
	sqc2 $vf4, 0x0($a0)
.L0013f70c:
	nop
	lw $v0, 0x4($v0)
	nop
.L0013f718:
	bne $v0, $zero, .L0013f64c
	 nop
.L0013f720:
	mtc1 $zero, $f0
	nop
	c.eq.s $f0, $f1
	nop
	bc1t .L0013f818
	 lui $v1, 0x3f80
	lw $v0, 0x0($s1)
	mtc1 $v1, $f0
	b .L0013f810
	 sub.s $f0, $f0, $f1
.L0013f748:
	lw $v1, 0xd4($v0)
	bne $v1, $zero, .L0013f804
	 addiu $a0, $v0, 0xc0
	addiu $v1, $v0, 0xb0
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($a0)
	mfc1 $t0, $f1
	nop
	qmtc2 $t0, $vf6
	mfc1 $t0, $f0
	nop
	qmtc2 $t0, $vf7
	vmulax.xyzw ACC, $vf4, $vf6x
	vmaddx.xyzw $vf12, $vf5, $vf7x
	sqc2 $vf12, 0x0($a0)
	lqc2 $vf4, 0x0($a0)
	vmul.xyzw $vf5, $vf4, $vf4
	vaddy.x $vf5, $vf5, $vf5y
	vaddz.x $vf5, $vf5, $vf5z
	vaddw.x $vf5, $vf5, $vf5w
	vsqrt Q, $vf5x
	vwaitq
	vaddq.x $vf5, $vf0, Q
	vnop
	vnop
	vdiv Q, $vf0w, $vf5x
	vsub.xyzw $vf6, $vf0, $vf0
	vwaitq
	vmulq.xyzw $vf6, $vf4, Q
	sqc2 $vf6, 0x0($a0)
	lw $v1, 0x0($v0)
	beq $v1, $zero, .L0013f7d8
	 nop
	lw $v1, 0xd0($v0)
	beq $v1, $zero, .L0013f804
	 nop
.L0013f7d8:
	addiu $a0, $v0, 0x50
	addiu $v1, $v0, 0xa0
	mfc1 $t7, $f1
	nop
	qmtc2 $t7, $vf6
	vsubx.w $vf6, $vf0, $vf6x
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($a0)
	vmulax.xyzw ACC, $vf4, $vf6x
	vmaddw.xyzw $vf4, $vf5, $vf6w
	sqc2 $vf4, 0x0($a0)
.L0013f804:
	nop
	lw $v0, 0x4($v0)
	nop
.L0013f810:
	bne $v0, $zero, .L0013f748
	 nop
.L0013f818:
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	b .L0013f850
	 lw $a0, 0x8($s1)
.L0013f828:
	lhu $a0, 0x2c($s1)
	lw $v1, 0x14($s1)
	lw $v0, 0xc($s1)
	mult $v1, $v1, $a0
	addu $v0, $v0, $v1
	sw $v0, 0x10($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_old_key
	 lw $a0, 0x10($s1)
	lw $a0, 0x8($s1)
.L0013f850:
	jal skeleton_decode_new_key
	 lw $a1, 0x0($s1)
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	lb $v0, 0x30($s1)
	daddu $a0, $s0, $zero
	addiu $v0, $v0, -0x1
	sb $v0, 0x30($s1)
	jal player_get_animation_blend_speed
	 sw $zero, 0x1c($s1)
	lh $v1, 0x26($s1)
	addu $v0, $v1, $v0
	mult $v0, $s2, $v0
	sh $v0, 0x2a($s1)
	lh $v0, 0x2a($s1)
	bne $s0, $zero, .L0013f8ac
	 sw $v0, 0x20($s1)
	daddu $a0, $s1, $zero
	addiu $a1, $zero, 0x3
	jal skeleton_blend_pose
	 addiu $a2, $zero, 0x1
	b .L0013fdb4
	 nop
.L0013f8ac:
	daddu $a0, $s1, $zero
	daddu $a2, $s0, $zero
	addiu $a1, $zero, 0x3
	jal skeleton_blend_player_pose
	 addiu $a3, $zero, 0x1
	b .L0013fdb4
	 nop
	lw $v0, 0x44($s1)
	lw $v1, 0x18($s1)
	lhu $a0, 0x6($v0)
	lhu $a1, 0x8($v0)
	bgez $v1, .L0013f8ec
	 andi $v0, $v1, 0xfff
	beq $v0, $zero, .L0013f8ec
	 nop
	addiu $v0, $v0, -0x1000
.L0013f8ec:
	sw $v0, 0x1c($s1)
	lw $v1, 0x18($s1)
	subu $v0, $a1, $a0
	sra $t4, $v1, 0xc
	bne $t4, $v0, .L0013f908
	 addiu $t5, $t4, 0x1
	daddu $t5, $zero, $zero
.L0013f908:
	addu $v1, $a0, $t4
	addu $v0, $a0, $t5
	sh $v1, 0x2c($s1)
	sh $v0, 0x2e($s1)
	lw $v1, 0x44($s1)
	lh $v0, 0x24($s1)
	lh $v1, 0x4($v1)
	addu $v0, $v1, $v0
	mult $v0, $s2, $v0
	sh $v0, 0x28($s1)
	lh $v1, 0x28($s1)
	lw $v0, 0x18($s1)
	addu $v0, $v0, $v1
	sw $v0, 0x18($s1)
	lw $a2, 0x18($s1)
	bgez $a2, .L0013f960
	 subu $v0, $a1, $a0
	subu $v0, $a1, $a0
	addiu $v0, $v0, 0x1
	sll $v0, $v0, 0xc
	b .L0013f978
	 addu $a2, $a2, $v0
.L0013f960:
	addiu $v0, $v0, 0x1
	sll $v1, $v0, 0xc
	slt $v0, $a2, $v1
	bne $v0, $zero, .L0013f978
	 nop
	subu $a2, $a2, $v1
.L0013f978:
	sw $a2, 0x18($s1)
	addiu $v0, $zero, 0xc0
	sh $v0, 0x26($s1)
	lh $v1, 0x26($s1)
	addiu $v0, $zero, 0x5
	mult $v1, $v1, $s2
	sh $v1, 0x2a($s1)
	lh $a0, 0x2a($s1)
	lw $v1, 0x20($s1)
	addu $v1, $v1, $a0
	sw $v1, 0x20($s1)
	lb $v1, 0x30($s1)
	bne $v1, $v0, .L0013f9f8
	 nop
	lw $v0, 0x20($s1)
	slti $v0, $v0, 0x1000
	bne $v0, $zero, .L0013f9f8
	 nop
	sw $zero, 0x20($s1)
	addiu $v0, $zero, 0x1
	sh $zero, 0x2a($s1)
	daddu $a1, $s0, $zero
	sh $zero, 0x26($s1)
	daddu $a0, $s1, $zero
	sb $v0, 0x30($s1)
	lw $v0, 0x44($s1)
	sw $v0, 0x40($s1)
	lhu $v0, 0x2c($s1)
	jal skeleton_update_animation
	 sh $v0, 0x2e($s1)
	b .L0013fdb4
	 nop
.L0013f9f8:
	lwc1 $f1, 0x20($s1)
	lui $v0, 0x4580
	mtc1 $v0, $f0
	lw $a0, 0x40($s1)
	lw $v1, 0x14($s1)
	lw $v0, 0x4($s1)
	cvt.s.w $f1, $f1
	lhu $a0, 0x6($a0)
	addu $a0, $t4, $a0
	mult $v1, $v1, $a0
	addu $v0, $v0, $v1
	sw $v0, 0x10($s1)
	lw $a0, 0x10($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_old_key
	 div.s $f3, $f1, $f0
	lw $a0, 0x44($s1)
	lw $v1, 0x14($s1)
	lw $v0, 0x4($s1)
	lhu $a0, 0x6($a0)
	addu $a0, $t4, $a0
	mult $v1, $v1, $a0
	addu $v0, $v0, $v1
	sw $v0, 0x8($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_new_key
	 lw $a0, 0x8($s1)
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	mtc1 $zero, $f0
	nop
	c.eq.s $f0, $f3
	nop
	bc1t .L0013fb68
	 lui $v1, 0x3f80
	lw $v0, 0x0($s1)
	mtc1 $v1, $f0
	daddu $a0, $zero, $zero
	b .L0013fb60
	 sub.s $f0, $f0, $f3
.L0013fa98:
	lw $v1, 0xd4($v0)
	bne $v1, $zero, .L0013fb54
	 addiu $a1, $v0, 0xc0
	addiu $v1, $v0, 0xb0
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($a1)
	mfc1 $t0, $f3
	nop
	qmtc2 $t0, $vf6
	mfc1 $t0, $f0
	nop
	qmtc2 $t0, $vf7
	vmulax.xyzw ACC, $vf4, $vf6x
	vmaddx.xyzw $vf12, $vf5, $vf7x
	sqc2 $vf12, 0x0($a1)
	sll $v1, $a0, 0x5
	addu $a2, $t3, $v1
	lqc2 $vf4, 0x0($a1)
	vmul.xyzw $vf5, $vf4, $vf4
	vaddy.x $vf5, $vf5, $vf5y
	vaddz.x $vf5, $vf5, $vf5z
	vaddw.x $vf5, $vf5, $vf5w
	vsqrt Q, $vf5x
	vwaitq
	vaddq.x $vf5, $vf0, Q
	vnop
	vnop
	vdiv Q, $vf0w, $vf5x
	vsub.xyzw $vf6, $vf0, $vf0
	vwaitq
	vmulq.xyzw $vf6, $vf4, Q
	sqc2 $vf6, 0x0($a2)
	lw $v1, 0x0($v0)
	bne $v1, $zero, .L0013fb54
	 nop
	addiu $a2, $a2, 0x10
	addiu $a1, $v0, 0xa0
	addiu $v1, $v0, 0x50
	mfc1 $t7, $f3
	nop
	qmtc2 $t7, $vf6
	vsubx.w $vf6, $vf0, $vf6x
	lqc2 $vf4, 0x0($a1)
	lqc2 $vf5, 0x0($v1)
	vmulax.xyzw ACC, $vf4, $vf6x
	vmaddw.xyzw $vf4, $vf5, $vf6w
	sqc2 $vf4, 0x0($a2)
.L0013fb54:
	nop
	lw $v0, 0x4($v0)
	addiu $a0, $a0, 0x1
.L0013fb60:
	bne $v0, $zero, .L0013fa98
	 nop
.L0013fb68:
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	lw $a0, 0x40($s1)
	lw $v1, 0x14($s1)
	lw $v0, 0x4($s1)
	lhu $a0, 0x6($a0)
	addu $a0, $t5, $a0
	mult $v1, $v1, $a0
	addu $v0, $v0, $v1
	sw $v0, 0x10($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_old_key
	 lw $a0, 0x10($s1)
	lw $a0, 0x44($s1)
	lw $v1, 0x14($s1)
	lw $v0, 0x4($s1)
	lhu $a0, 0x6($a0)
	addu $a0, $t5, $a0
	mult $v1, $v1, $a0
	addu $v0, $v0, $v1
	sw $v0, 0x8($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_new_key
	 lw $a0, 0x8($s1)
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	mtc1 $zero, $f0
	nop
	c.eq.s $f0, $f3
	nop
	bc1t .L0013fcc0
	 lui $v1, 0x3f80
	lw $v0, 0x0($s1)
	mtc1 $v1, $f0
	daddu $a0, $zero, $zero
	b .L0013fcb8
	 sub.s $f0, $f0, $f3
.L0013fbfc:
	lw $v1, 0xd4($v0)
	bne $v1, $zero, .L0013fcac
	 addiu $a1, $v0, 0xb0
	addiu $v1, $v0, 0xc0
	lqc2 $vf4, 0x0($a1)
	lqc2 $vf5, 0x0($v1)
	mfc1 $t0, $f3
	nop
	qmtc2 $t0, $vf6
	mfc1 $t0, $f0
	nop
	qmtc2 $t0, $vf7
	vmulax.xyzw ACC, $vf4, $vf6x
	vmaddx.xyzw $vf12, $vf5, $vf7x
	sqc2 $vf12, 0x0($a1)
	lqc2 $vf4, 0x0($a1)
	vmul.xyzw $vf5, $vf4, $vf4
	vaddy.x $vf5, $vf5, $vf5y
	vaddz.x $vf5, $vf5, $vf5z
	vaddw.x $vf5, $vf5, $vf5w
	vsqrt Q, $vf5x
	vwaitq
	vaddq.x $vf5, $vf0, Q
	vnop
	vnop
	vdiv Q, $vf0w, $vf5x
	vsub.xyzw $vf6, $vf0, $vf0
	vwaitq
	vmulq.xyzw $vf6, $vf4, Q
	sqc2 $vf6, 0x0($a1)
	lw $v1, 0x0($v0)
	bne $v1, $zero, .L0013fcac
	 nop
	addiu $a1, $v0, 0xa0
	addiu $v1, $v0, 0x50
	mfc1 $t7, $f3
	nop
	qmtc2 $t7, $vf6
	vsubx.w $vf6, $vf0, $vf6x
	lqc2 $vf4, 0x0($a1)
	lqc2 $vf5, 0x0($v1)
	vmulax.xyzw ACC, $vf4, $vf6x
	vmaddw.xyzw $vf4, $vf5, $vf6w
	sqc2 $vf4, 0x0($a1)
.L0013fcac:
	nop
	lw $v0, 0x4($v0)
	addiu $a0, $a0, 0x1
.L0013fcb8:
	bne $v0, $zero, .L0013fbfc
	 nop
.L0013fcc0:
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	lw $v0, 0x0($s1)
	b .L0013fd00
	 daddu $a0, $zero, $zero
.L0013fcd4:
	lw $v1, 0xd4($v0)
	bne $v1, $zero, .L0013fcf4
	 sll $v1, $a0, 0x5
	addu $v1, $t3, $v1
	lq $t7, 0x0($v1)
	sq $t7, 0xc0($v0)
	lq $t7, 0x10($v1)
	sq $t7, 0x50($v0)
.L0013fcf4:
	nop
	lw $v0, 0x4($v0)
	addiu $a0, $a0, 0x1
.L0013fd00:
	bne $v0, $zero, .L0013fcd4
	 nop
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	addiu $a1, $zero, 0x1
	daddu $a2, $s0, $zero
	daddu $a0, $s1, $zero
	jal skeleton_blend_player_pose
	 daddu $a3, $a1, $zero
	addiu $v1, $zero, 0x5
	b .L0013fdb4
	 sb $v1, 0x30($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_old_key
	 lw $a0, 0x8($s1)
	lw $a1, 0x0($s1)
	jal skeleton_decode_new_key
	 daddu $a0, $v0, $zero
	sw $zero, 0x18($s1)
	daddu $a0, $v0, $zero
	lhu $v1, 0x2e($s1)
	addiu $v0, $zero, 0x1
	addiu $v1, $v1, 0x1
	sh $v1, 0x2e($s1)
	sb $v0, 0x30($s1)
	sw $a0, 0x8($s1)
	jal skeleton_align_key_rotations
	 daddu $a0, $s1, $zero
	bne $s0, $zero, .L0013fd90
	 addiu $a1, $zero, 0x1
	addiu $a1, $zero, 0x1
	daddu $a0, $s1, $zero
	jal skeleton_blend_pose
	 daddu $a2, $a1, $zero
	b .L0013fda4
	 lw $v0, 0x44($s1)
.L0013fd90:
	daddu $a2, $s0, $zero
	daddu $a0, $s1, $zero
	jal skeleton_blend_player_pose
	 daddu $a3, $a1, $zero
	lw $v0, 0x44($s1)
.L0013fda4:
	lhu $a1, 0x6($v0)
	lhu $a2, 0x8($v0)
	jal skeleton_advance_anim_time
	 daddu $a0, $s1, $zero
.L0013fdb4:
	ld $ra, 0x40($sp)
.L0013fdb8:
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x50
