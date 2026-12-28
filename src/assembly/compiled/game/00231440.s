/* FUN_00231440, 480 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl aid_update_hit_tint
aid_update_hit_tint:
	addiu $sp, $sp, -0x40
	addiu $v0, $zero, 0x2
	sd $ra, 0x20($sp)
	mtc1 $zero, $f7
	sq $s1, 0x10($sp)
	sq $s0, 0x0($sp)
	lhu $v1, 0xb8($a0)
	lw $s0, 0x4($a0)
	beq $v1, $v0, .L002314d4
	 daddu $s1, $a0, $zero
	addiu $v0, $zero, 0x1
	beq $v1, $v0, .L00231490
	 nop
	beq $v1, $zero, .L00231484
	 nop
	b .L0023152c
	 lwc1 $f5, 0x19c($s0)
.L00231484:
	swc1 $f7, 0xb0($s1)
	b .L00231528
	 swc1 $f7, 0xb4($s1)
.L00231490:
	jal frame_get_seconds
	 nop
	lwc1 $f1, 0xb4($s1)
	lui $v0, 0x3f80
	mtc1 $v0, $f2
	add.s $f7, $f1, $f0
	c.lt.s $f7, $f2
	nop
	bc1t .L00231528
	 swc1 $f7, 0xb4($s1)
	lui $v0, 0x4000
	sw $v0, 0xb4($s1)
	mov.s $f7, $f2
	lhu $v0, 0xb8($s1)
	addiu $v0, $v0, 0x1
	b .L00231528
	 sh $v0, 0xb8($s1)
.L002314d4:
	jal frame_get_seconds
	 nop
	lwc1 $f3, 0xb4($s1)
	lui $v0, 0x4000
	mtc1 $v0, $f2
	mtc1 $zero, $f1
	nop
	sub.s $f0, $f3, $f0
	swc1 $f0, 0xb4($s1)
	mov.s $f0, $f0
	div.s $f7, $f0, $f2
	nop
	nop
	c.le.s $f7, $f1
	nop
	bc1f .L00231528
	 nop
	swc1 $f1, 0xb4($s1)
	sh $zero, 0xb8($s1)
	mov.s $f7, $f1
	swc1 $f1, 0xb0($s1)
.L00231528:
	lwc1 $f5, 0x19c($s0)
.L0023152c:
	lui $v0, 0x42c8
	lwc1 $f0, 0x1a0($s0)
	lui $v1, 0xc28c
	mtc1 $v0, $f4
	addiu $a0, $sp, 0x3c
	mtc1 $v1, $f3
	lui $v0, 0x437f
	lui $v1, 0xc316
	mtc1 $v0, $f8
	div.s $f5, $f5, $f0
	lui $v0, 0xc2be
	mtc1 $v1, $f2
	mul.s $f5, $f5, $f5
	mtc1 $v0, $f1
	lui $v1, 0xc282
	mul.s $f2, $f2, $f5
	lui $v0, 0x4300
	mul.s $f1, $f1, $f5
	mtc1 $v1, $f0
	add.s $f2, $f8, $f2
	mul.s $f0, $f0, $f5
	add.s $f1, $f8, $f1
	add.s $f0, $f8, $f0
	mtc1 $v0, $f6
	cvt.w.s $f2, $f2
	mfc1 $v0, $f2
	cvt.w.s $f1, $f1
	sw $v0, 0x30($sp)
	mfc1 $v0, $f1
	mul.s $f3, $f3, $f5
	sw $v0, 0x34($sp)
	cvt.w.s $f0, $f0
	mfc1 $v0, $f0
	add.s $f3, $f4, $f3
	sw $v0, 0x38($sp)
	cvt.w.s $f6, $f6
	mfc1 $v0, $f6
	cvt.w.s $f3, $f3
	sw $v0, 0x0($a0)
	lwc1 $f0, 0x0($a0)
	lwc1 $f1, 0xb0($s1)
	mfc1 $a2, $f3
	cvt.s.w $f0, $f0
	mul.s $f1, $f7, $f1
	sub.s $f0, $f0, $f1
	cvt.w.s $f0, $f0
	mfc1 $v0, $f0
	nop
	sw $v0, 0x0($a0)
	lhu $a1, 0xe($s0)
	jal texture_layer_set_alpha_by_id
	 lhu $a0, 0xc($s0)
	lhu $a0, 0xc($s0)
	lhu $a1, 0xe($s0)
	jal texture_layer_set_color_by_id
	 addiu $a2, $sp, 0x30
	ld $ra, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x40
