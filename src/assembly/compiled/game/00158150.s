/* FUN_00158150, 1164 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl message_cache_glyph
message_cache_glyph:
	addiu $sp, $sp, -0xa0
	dsll32 $t4, $a0, 0x10
	sd $ra, 0x90($sp)
	lui $t5, %hi(D_01d2f078)
	sq $s8, 0x80($sp)
	lui $at, %hi(message_font_size_index)
	sq $s7, 0x70($sp)
	dsra32 $t4, $t4, 0x10
	sq $s6, 0x60($sp)
	addiu $t5, $t5, %lo(D_01d2f078)
	sq $s5, 0x50($sp)
	sq $s4, 0x40($sp)
	sq $s3, 0x30($sp)
	daddu $s4, $zero, $zero
	sq $s2, 0x20($sp)
	addiu $s3, $zero, -0x1
	sq $s1, 0x10($sp)
	lui $s2, %hi(D_01d2f6b8)
	sq $s0, 0x0($sp)
	lui $s1, %hi(D_01d2f398)
	lh $s7, %lo(message_font_size_index)($at)
	addiu $s1, $s1, %lo(D_01d2f398)
	addiu $s2, $s2, %lo(D_01d2f6b8)
	lui $at, %hi(D_01d2f9d8)
	sll $s6, $s7, 0x3
	lh $s5, %lo(D_01d2f9d8)($at)
	subu $s6, $s6, $s7
	sll $s6, $s6, 0xc
	addu $t4, $t4, $s6
	andi $t4, $t4, 0xffff
	b .L001582a0
	 andi $s6, $t4, 0xffff
.L001581d0:
	sll $s4, $s5, 0x1
	addu $s7, $t5, $s4
	lhu $s7, 0x0($s7)
	bne $s6, $s7, .L0015828c
	 lui $at, %hi(D_01d2f9d8)
	lh $v0, %lo(D_01d2f9d8)($at)
	bne $s5, $v0, .L001581f8
	 daddu $v0, $s5, $zero
	b .L001585b0
	 ld $ra, 0x90($sp)
.L001581f8:
	addu $v0, $s1, $s4
	lh $a0, 0x0($v0)
	addiu $v0, $zero, -0x1
	beq $a0, $v0, .L0015821c
	 addu $v1, $s2, $s4
	sll $v0, $a0, 0x1
	lh $v1, 0x0($v1)
	addu $v0, $s2, $v0
	sh $v1, 0x0($v0)
.L0015821c:
	nop
	sll $a1, $s5, 0x1
	addu $v1, $s2, $a1
	addiu $v0, $zero, -0x1
	lh $a0, 0x0($v1)
	beq $a0, $v0, .L00158248
	 addu $v1, $s1, $a1
	sll $v0, $a0, 0x1
	lh $v1, 0x0($v1)
	addu $v0, $s1, $v0
	sh $v1, 0x0($v0)
.L00158248:
	sll $a0, $s5, 0x1
	addu $v1, $s2, $a0
	addiu $a1, $zero, -0x1
	addu $a0, $s1, $a0
	lui $at, %hi(D_01d2f9d8)
	sh $a1, 0x0($a0)
	daddu $v0, $s5, $zero
	lh $a0, %lo(D_01d2f9d8)($at)
	sh $a0, 0x0($v1)
	lui $at, %hi(D_01d2f9d8)
	lh $v1, %lo(D_01d2f9d8)($at)
	sll $v1, $v1, 0x1
	lui $at, %hi(D_01d2f9d8)
	addu $v1, $s1, $v1
	sh $s5, 0x0($v1)
	b .L001585ac
	 sh $s5, %lo(D_01d2f9d8)($at)
.L0015828c:
	nop
	addu $s7, $s2, $s4
	daddu $s4, $s5, $zero
	lh $s5, 0x0($s7)
	nop
.L001582a0:
	bne $s5, $s3, .L001581d0
	 lui $at, %hi(D_01d2f9da)
	addiu $s6, $zero, 0x190
	lh $s5, %lo(D_01d2f9da)($at)
	bne $s5, $s6, .L001582d8
	 nop
	daddu $s5, $s4, $zero
	sll $s4, $s4, 0x1
	addu $s4, $s1, $s4
	lh $s4, 0x0($s4)
	sll $s4, $s4, 0x1
	addu $s4, $s2, $s4
	b .L001582e4
	 sh $s3, 0x0($s4)
.L001582d8:
	addiu $s3, $s5, 0x1
	lui $at, %hi(D_01d2f9da)
	sh $s3, %lo(D_01d2f9da)($at)
.L001582e4:
	sll $s6, $s5, 0x1
	addiu $s3, $zero, -0x1
	addu $s4, $t5, $s6
	lui $at, %hi(D_01d2f9d8)
	sh $t4, 0x0($s4)
	addu $t5, $s2, $s6
	addu $t4, $s1, $s6
	sh $s3, 0x0($t4)
	lh $t4, %lo(D_01d2f9d8)($at)
	sh $t4, 0x0($t5)
	lui $at, %hi(D_01d2f9d8)
	lh $t4, %lo(D_01d2f9d8)($at)
	beq $t4, $s3, .L00158328
	 lui $at, %hi(D_01d2f9d8)
	sll $t4, $t4, 0x1
	addu $t4, $s1, $t4
	sh $s5, 0x0($t4)
.L00158328:
	lui $t5, %hi(message_font_tables)
	sh $s5, %lo(D_01d2f9d8)($at)
	addiu $t5, $t5, %lo(message_font_tables)
	lui $at, %hi(message_font_size_index)
	daddu $s2, $zero, $zero
	lw $s1, %lo(message_font_size_index)($at)
	andi $t4, $a0, 0xffff
	sll $s1, $s1, 0x2
	addu $t5, $t5, $s1
	lw $s7, 0x0($t5)
	b .L0015836c
	 daddu $s3, $s7, $zero
.L00158358:
	andi $t5, $s1, 0xffff
	slt $at, $t4, $t5
	bne $at, $zero, .L0015836c
	 nop
	addiu $s2, $s2, 0x1
.L0015836c:
	nop
	lhu $s1, 0x0($s3)
	bne $s1, $zero, .L00158358
	 addiu $s3, $s3, 0x2
	addiu $t4, $zero, 0x19
	andi $t5, $a0, 0xffff
	div $zero, $s5, $t4
	srl $s3, $s5, 0x1f
	sll $t4, $t5, 0x1
	addu $t5, $t4, $s7
	lhu $s1, 0xf0($t5)
	lui $t4, 0x51eb
	ori $t4, $t4, 0x851f
	mfhi $t5
	mult $t4, $s5
	sll $t4, $t5, 0x2
	addu $t4, $t4, $t5
	mfhi $t5
	sll $t4, $t4, 0x2
	sra $t5, $t5, 0x3
	addu $s3, $t5, $s3
	sll $t5, $s3, 0x4
	subu $t5, $t5, $s3
	sll $t5, $t5, 0xa
	addu $t4, $t4, $t5
	bgez $t4, .L001583e0
	 sra $s3, $t4, 0x1
	addiu $t4, $t4, 0x1
	sra $s3, $t4, 0x1
.L001583e0:
	lui $t5, %hi(message_work)
	andi $t4, $a0, 0xffff
	addiu $t5, $t5, %lo(message_work)
	slti $at, $t4, 0xe0
	addu $t5, $t5, $s3
	beq $at, $zero, .L00158408
	 addiu $s3, $t5, 0x80
	addu $t4, $t4, $s7
	b .L00158428
	 lbu $s4, 0x10($t4)
.L00158408:
	lui $at, %hi(message_font_size_index)
	lui $t4, %hi(message_font_glyph_sizes)
	lw $t5, %lo(message_font_size_index)($at)
	addiu $t4, $t4, %lo(message_font_glyph_sizes)
	sll $t5, $t5, 0x2
	addu $t4, $t4, $t5
	lh $s4, 0x0($t4)
	nop
.L00158428:
	lui $at, %hi(message_font_size_index)
	lui $t4, %hi(message_font_glyph_heights)
	lw $t5, %lo(message_font_size_index)($at)
	addiu $t4, $t4, %lo(message_font_glyph_heights)
	sll $t5, $t5, 0x2
	addu $t4, $t4, $t5
	lh $s8, 0x0($t4)
	b .L00158464
	 daddu $s6, $zero, $zero
.L0015844c:
	sll $v0, $s6, 0x8
	daddu $a1, $zero, $zero
	addu $a0, $s3, $v0
	jal FUN_00110668
	 addiu $a2, $zero, 0xa
	addiu $s6, $s6, 0x1
.L00158464:
	nop
	slti $t4, $s6, 0x1e
	bne $t4, $zero, .L0015844c
	 andi $t4, $s1, 0xffff
	beq $t4, $zero, .L00158484
	 nop
	bne $s4, $zero, .L0015848c
	 sll $t5, $t4, 0x2
.L00158484:
	b .L001585ac
	 daddu $v0, $s5, $zero
.L0015848c:
	sll $t4, $s2, 0x12
	addu $t5, $s7, $t5
	addu $t4, $t5, $t4
	addu $t4, $t4, $zero
	addi $t5, $zero, 0x20
	xor $t6, $t6, $t6
	xor $t2, $t2, $t2
	xor $s0, $s0, $s0
	srl $s1, $s4, 0x1
	addi $s2, $zero, 0x100
	xor $t1, $t1, $t1
	subu $s1, $s2, $s1
.L001584bc:
	xor $t0, $t0, $t0
.L001584c0:
	xor $t3, $t3, $t3
	bnel $t2, $zero, .L00158558
	 addiu $t2, $t2, -0x1
	jal message_read_glyph_bits
	 addi $s2, $zero, 0x7
	add $t3, $t7, $zero
	bne $t7, $s2, .L00158558
	 nop
	jal message_read_glyph_bits
	 xor $t3, $t3, $t3
	bne $t7, $zero, .L00158558
	 add $t2, $t7, $zero
	jal message_read_glyph_bits
	 nop
	bne $t7, $zero, .L00158558
	 addi $t2, $t7, 0x7
	jal message_read_glyph_bits
	 nop
	bne $t7, $zero, .L00158558
	 addi $t2, $t7, 0xe
	jal message_read_glyph_bits
	 nop
	jal message_read_glyph_bits
	 add $t2, $t7, $zero
	sll $t7, $t7, 0x3
	or $t7, $t7, $t2
	bne $t7, $zero, .L00158558
	 addi $t2, $t7, 0x15
	jal message_read_glyph_bits
	 nop
	jal message_read_glyph_bits
	 add $t2, $t7, $zero
	sll $t7, $t7, 0x3
	jal message_read_glyph_bits
	 or $t2, $t2, $t7
	sll $t7, $t7, 0x6
	or $t7, $t7, $t2
	addi $t2, $t7, 0x54
.L00158558:
	andi $s2, $t0, 0x1
	beql $s2, $zero, .L00158574
	 add $s0, $t3, $zero
	sll $t3, $t3, 0x4
	or $t3, $t3, $s0
	sb $t3, 0x0($s3)
	addiu $s3, $s3, 0x1
.L00158574:
	addi $t0, $t0, 0x1
	bne $t0, $s4, .L001584c0
	 andi $s2, $s4, 0x1
	bnel $s2, $zero, .L00158588
	 sb $s0, 0x0($s3)
.L00158588:
	addi $t1, $t1, 0x1
	bne $t1, $s8, .L001584bc
	 addu $s3, $s3, $s1
	lui $at, %hi(message_state_flags)
	daddu $v0, $s5, $zero
	lw $v1, %lo(message_state_flags)($at)
	ori $v1, $v1, 0x4
	lui $at, %hi(message_state_flags)
	sw $v1, %lo(message_state_flags)($at)
.L001585ac:
	ld $ra, 0x90($sp)
.L001585b0:
	lq $s8, 0x80($sp)
	lq $s7, 0x70($sp)
	lq $s6, 0x60($sp)
	lq $s5, 0x50($sp)
	lq $s4, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0xa0
