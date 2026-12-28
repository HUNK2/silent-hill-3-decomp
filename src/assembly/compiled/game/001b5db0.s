/* FUN_001b5db0, 696 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl texture_set_slot_address
texture_set_slot_address:
	addiu $sp, $sp, -0x80
	addiu $v0, $zero, 0x5
	sd $ra, 0x70($sp)
	addiu $v1, $zero, 0x1
	sq $s6, 0x60($sp)
	sq $s5, 0x50($sp)
	sq $s4, 0x40($sp)
	daddu $s5, $a1, $zero
	sq $s3, 0x30($sp)
	subu $s5, $v0, $s5
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	daddu $s2, $a0, $zero
	sq $s0, 0x0($sp)
	addiu $s4, $s2, 0x370
	lw $s0, 0x20($a0)
	lw $s1, 0x24($a0)
	lbu $a1, 0x1a($s0)
	lhu $v0, 0x8($s0)
	daddu $a0, $s5, $zero
	movz $v1, $zero, $a1
	srav $v0, $v0, $v1
	jal gs_display_get_buffer_address
	 srl $s6, $v0, 0x6
	daddu $s3, $v0, $zero
	jal gs_display_get_palette_base
	 daddu $a0, $s5, $zero
	sw $s5, 0x20($s4)
	addiu $v1, $zero, 0x50
	sd $v1, 0x38($s4)
	dsll32 $a1, $s6, 0x0
	lbu $a0, 0x18($s0)
	dsrl32 $a1, $a1, 0x0
	dsll32 $a3, $s3, 0x0
	dsll $t0, $a1, 0x10
	dsrl32 $a3, $a3, 0x0
	dsll32 $a1, $a1, 0x10
	dsll32 $t1, $a3, 0x0
	addiu $v1, $zero, 0x13
	dsll $a2, $a0, 0x18
	or $a2, $t0, $a2
	dsll32 $a0, $a0, 0x18
	or $a2, $t1, $a2
	or $a1, $a1, $a2
	or $a0, $a0, $a1
	sd $a0, 0x30($s4)
	lbu $a1, 0x19($s0)
	andi $a0, $a1, 0x13
	beq $a0, $v1, .L001b5e84
	 addiu $a0, $zero, 0x50
	andi $v1, $a1, 0x14
	beq $v1, $zero, .L001b5f7c
	 lui $v1, 0x7000
.L001b5e84:
	dsll32 $v1, $v0, 0x0
	dsrl32 $v1, $v1, 0x0
	sd $a0, 0xb8($s4)
	dsll32 $a1, $v1, 0x0
	lui $a0, 0x1
	dsll32 $v1, $a0, 0x0
	addiu $t0, $s2, 0x80
	or $v1, $a0, $v1
	or $v1, $a1, $v1
	sd $v1, 0xb0($s4)
	lbu $a1, 0xc($s1)
	sltu $at, $zero, $a1
	beq $at, $zero, .L001b5f88
	 daddu $a2, $zero, $zero
	addiu $v1, $zero, 0x4
	lui $t1, 0x2000
	addiu $a0, $zero, 0x6
	dsll32 $v1, $v1, 0x0
	dsll32 $t4, $t1, 0x0
	addiu $t3, $zero, -0x19
.L001b5ed4:
	addu $t2, $s1, $a2
	dsll32 $t1, $v0, 0x0
	lbu $t5, 0x10($t2)
	dsrl32 $t1, $t1, 0x0
	addiu $a2, $a2, 0x1
	addiu $v0, $v0, 0x4
	sd $a0, 0x8($t0)
	dsll32 $t2, $t1, 0x5
	lhu $s5, 0x8($s0)
	dsll32 $t5, $t5, 0x3
	lbu $s4, 0x19($s0)
	sltu $t1, $a2, $a1
	lbu $t7, 0x1c($s0)
	lbu $t6, 0x1d($s0)
	sra $s5, $s5, 0x6
	dsll32 $s5, $s5, 0x0
	dsll $s4, $s4, 0x14
	dsra32 $s5, $s5, 0x0
	dsll $t7, $t7, 0x1a
	dsll $s5, $s5, 0xe
	dsll $t6, $t6, 0x1e
	or $s5, $a3, $s5
	or $s4, $s4, $s5
	or $t7, $t7, $s4
	or $t6, $t6, $t7
	or $t6, $t6, $v1
	or $t5, $t5, $t6
	or $t2, $t2, $t5
	or $t2, $t2, $t4
	sd $t2, 0x0($t0)
	lq $t2, 0x0($t0)
	sq $t2, 0x10($t0)
	lw $t2, 0x14($t0)
	and $t2, $t2, $t3
	sw $t2, 0x14($t0)
	lw $t2, 0x14($t0)
	ori $t2, $t2, 0x10
	sw $t2, 0x14($t0)
	bne $t1, $zero, .L001b5ed4
	 addiu $t0, $t0, 0x30
	b .L001b5f8c
	 addiu $a0, $zero, 0x6
.L001b5f7c:
	sw $v1, 0x400($s2)
	sw $zero, 0x404($s2)
	sd $zero, 0x408($s2)
.L001b5f88:
	addiu $a0, $zero, 0x6
.L001b5f8c:
	addiu $v1, $zero, 0x4
	sd $a0, 0x58($s2)
	dsll32 $v0, $v0, 0x0
	lhu $t2, 0x8($s0)
	dsrl32 $v0, $v0, 0x0
	lbu $t1, 0x19($s0)
	dsll32 $a0, $v0, 0x5
	lbu $t0, 0x1c($s0)
	dsll32 $v1, $v1, 0x0
	lbu $a2, 0x1d($s0)
	addiu $a1, $zero, 0x7
	daddu $v0, $s3, $zero
	sra $t2, $t2, 0x6
	dsll32 $t2, $t2, 0x0
	dsll $t1, $t1, 0x14
	dsra32 $t2, $t2, 0x0
	dsll $t0, $t0, 0x1a
	dsll $t2, $t2, 0xe
	dsll $a2, $a2, 0x1e
	or $t2, $a3, $t2
	or $t1, $t1, $t2
	or $t0, $t0, $t1
	or $a2, $a2, $t0
	or $a2, $a2, $v1
	or $a2, $a0, $a2
	sd $a2, 0x50($s2)
	sd $a1, 0x68($s2)
	lhu $t1, 0x8($s0)
	lbu $t0, 0x19($s0)
	lbu $a2, 0x1c($s0)
	lbu $a1, 0x1d($s0)
	sra $t1, $t1, 0x6
	dsll32 $t1, $t1, 0x0
	dsll $t0, $t0, 0x14
	dsra32 $t1, $t1, 0x0
	dsll $a2, $a2, 0x1a
	dsll $t1, $t1, 0xe
	dsll $a1, $a1, 0x1e
	or $a3, $a3, $t1
	or $a3, $t0, $a3
	or $a2, $a2, $a3
	or $a1, $a1, $a2
	or $v1, $a1, $v1
	or $v1, $a0, $v1
	sd $v1, 0x60($s2)
	ld $ra, 0x70($sp)
	lq $s6, 0x60($sp)
	lq $s5, 0x50($sp)
	lq $s4, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x80
