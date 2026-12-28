/* FUN_002a78f0, 432 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl title_menu_draw_text
title_menu_draw_text:
	addiu $sp, $sp, -0x50
	sd $ra, 0x40($sp)
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	daddu $s3, $a0, $zero
	sq $s1, 0x10($sp)
	daddu $s2, $a1, $zero
	sq $s0, 0x0($sp)
	daddu $s1, $a2, $zero
	daddu $s0, $a3, $zero
	jal title_menu_timer
	 addiu $a0, $zero, 0x3
	lui $v1, 0x3fe6
	lui $v0, 0x4049
	ori $v1, $v1, 0x6666
	ori $v0, $v0, 0xfdb
	mtc1 $v1, $f2
	mtc1 $v0, $f1
	nop
	div.s $f0, $f0, $f2
	nop
	nop
	jal math_sin
	 mul.s $f12, $f1, $f0
	lui $v0, 0x4280
	lui $at, %hi(D_0039817c)
	mtc1 $v0, $f1
	addiu $a0, $zero, 0x50
	abs.s $f0, $f0
	mul.s $f1, $f1, $f0
	lui $v0, 0x4240
	cvt.w.s $f1, $f1
	mtc1 $v0, $f2
	mfc1 $v1, $f1
	addiu $v0, $zero, 0x5
	mul.s $f1, $f2, $f0
	addiu $v1, $v1, 0x50
	sb $v1, %lo(D_0039817c)($at)
	lui $at, %hi(D_0039817d)
	mul.s $f0, $f2, $f0
	cvt.w.s $f1, $f1
	mfc1 $v1, $f1
	cvt.w.s $f0, $f0
	subu $v1, $a0, $v1
	sb $v1, %lo(D_0039817d)($at)
	lui $at, %hi(D_0039817e)
	mfc1 $v1, $f0
	nop
	subu $v1, $a0, $v1
	beq $s0, $v0, .L002a79d8
	 sb $v1, %lo(D_0039817e)($at)
	addiu $v0, $zero, 0x1
	beq $s0, $v0, .L002a79d8
	 nop
	beq $s0, $zero, .L002a79d8
	 nop
	b .L002a79dc
	 nop
.L002a79d8:
	daddu $v0, $zero, $zero
.L002a79dc:
	beq $v0, $zero, .L002a7a20
	 lui $at, %hi(D_00398174)
	lbu $a0, %lo(D_00398174)($at)
	lui $at, %hi(D_00398175)
	lbu $a1, %lo(D_00398175)($at)
	lui $at, %hi(D_00398176)
	lbu $a2, %lo(D_00398176)($at)
	lui $at, %hi(D_00398177)
	jal message_set_color
	 lbu $a3, %lo(D_00398177)($at)
	jal message_get_common_file
	 nop
	daddu $a0, $v0, $zero
	andi $a1, $s3, 0xffff
	addiu $a2, $s2, 0x4
	jal message_draw
	 addiu $a3, $s1, 0x4
.L002a7a20:
	lui $v0, %hi(D_00398170)
	sll $a2, $s0, 0x2
	addiu $v0, $v0, %lo(D_00398170)
	addu $v1, $v0, $a2
	lui $v0, %hi(D_00398171)
	lbu $a0, 0x0($v1)
	addiu $v0, $v0, %lo(D_00398171)
	addu $v0, $v0, $a2
	lbu $a1, 0x0($v0)
	lui $v0, %hi(D_00398172)
	addiu $v0, $v0, %lo(D_00398172)
	addu $v1, $v0, $a2
	lui $v0, %hi(D_00398173)
	addiu $v0, $v0, %lo(D_00398173)
	addu $v0, $v0, $a2
	lbu $a3, 0x0($v0)
	jal message_set_color
	 lbu $a2, 0x0($v1)
	jal message_get_common_file
	 nop
	andi $a1, $s3, 0xffff
	daddu $a2, $s2, $zero
	daddu $a3, $s1, $zero
	jal message_draw
	 daddu $a0, $v0, $zero
	ld $ra, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x50
