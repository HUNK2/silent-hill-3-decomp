/* FUN_001ed4c0, 2812 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl screen_filter_build_blur_packet
screen_filter_build_blur_packet:
	addiu $sp, $sp, -0x1a0
	addiu $v0, $zero, 0x1
	sd $ra, 0x90($sp)
	sq $s8, 0x80($sp)
	sq $s7, 0x70($sp)
	sq $s6, 0x60($sp)
	daddu $s7, $a3, $zero
	sq $s5, 0x50($sp)
	daddu $s6, $a2, $zero
	sq $s4, 0x40($sp)
	sq $s3, 0x30($sp)
	daddu $s4, $t0, $zero
	sq $s2, 0x20($sp)
	daddu $s3, $t1, $zero
	sq $s1, 0x10($sp)
	daddu $s2, $a1, $zero
	sq $s0, 0x0($sp)
	sw $a0, 0xf0($sp)
	daddu $s0, $zero, $zero
	sw $v0, 0xe0($sp)
	lw $s1, 0x0($a0)
	jal gs_display_get_buffer_address
	 addiu $a0, $zero, 0x7
	bgez $v0, .L001ed52c
	 sra $s5, $v0, 0x5
	addiu $v0, $v0, 0x1f
	sra $s5, $v0, 0x5
.L001ed52c:
	jal gs_display_get_buffer_address
	 addiu $a0, $zero, 0x1
	bgez $v0, .L001ed544
	 sra $v1, $v0, 0x5
	addiu $v0, $v0, 0x1f
	sra $v1, $v0, 0x5
.L001ed544:
	lui $v0, 0x4
	addiu $a0, $zero, 0x4c
	or $v0, $v1, $v0
	addiu $t1, $zero, 0x6
	sw $v0, 0x120($sp)
	addiu $a2, $sp, 0x130
	lui $v0, 0x8
	sw $zero, 0x124($sp)
	or $v0, $s5, $v0
	sd $a0, 0x128($sp)
	sw $v0, 0x0($a2)
	dsll32 $v1, $t1, 0x0
	sd $a0, 0x138($sp)
	lui $v0, 0x6402
	sw $zero, 0x134($sp)
	or $a3, $v0, $v1
	sd $t1, 0x108($sp)
	lui $v0, 0x2001
	lhu $t0, 0x0($a2)
	or $a1, $v0, $v1
	addiu $v1, $zero, 0x7800
	addiu $a0, $zero, 0x18
	dsll32 $v0, $v1, 0x0
	or $v0, $v1, $v0
	lhu $a2, 0x120($sp)
	sll $v1, $t0, 0x5
	or $v1, $v1, $a3
	sd $t1, 0x118($sp)
	sd $v1, 0x100($sp)
	sd $a0, 0x168($sp)
	sd $v0, 0x160($sp)
	sll $v1, $a2, 0x5
	or $v1, $v1, $a1
	jal gs_display_get_xyoffset_reg
	 sd $v1, 0x110($sp)
	lq $a0, 0x0($v0)
	lui $v0, 0xff
	sq $a0, 0x170($sp)
	ori $v1, $v0, 0xff
	addiu $v0, $zero, 0x18
	dsll32 $v1, $v1, 0x0
	sd $v1, 0x140($sp)
	jal gs_display_get_scissor_reg
	 sd $v0, 0x148($sp)
	lq $t1, 0x0($v0)
	lui $a3, 0x1000
	lui $v1, 0x5000
	ori $t0, $a3, 0x8
	ori $a2, $v1, 0x8
	addiu $a1, $zero, 0xe
	ori $a0, $zero, 0x8007
	addiu $v1, $zero, 0x3f
	sltiu $at, $s3, 0x6
	sq $t1, 0x150($sp)
	sw $t0, 0x0($s1)
	sw $zero, 0x4($s1)
	sw $zero, 0x8($s1)
	sw $a2, 0xc($s1)
	sw $zero, 0x1c($s1)
	sw $a1, 0x18($s1)
	sw $a3, 0x14($s1)
	sw $a0, 0x10($s1)
	sd $v1, 0x28($s1)
	beq $at, $zero, .L001ed784
	 sd $zero, 0x20($s1)
	lui $a0, %hi(D_003bfd30)
	sll $v1, $s3, 0x2
	addiu $a0, $a0, %lo(D_003bfd30)
	addu $v1, $v1, $a0
	lw $v1, 0x0($v1)
	jr $v1
	 nop
	addiu $a0, $zero, 0x47
	dsll32 $v1, $s4, 0x0
	sd $a0, 0x38($s1)
	lui $at, %hi(screen_filter_blur_dest_alpha_test_is_enabled)
	lbu $a1, %lo(screen_filter_blur_dest_alpha_test_is_enabled)($at)
	dsra32 $v1, $v1, 0x0
	dsll $v1, $v1, 0x4
	ori $a2, $v1, 0xa
	lui $v1, 0x3
	lui $at, %hi(screen_filter_blur_dest_alpha_test_mode)
	dsll $a1, $a1, 0xe
	lbu $a0, %lo(screen_filter_blur_dest_alpha_test_mode)($at)
	or $a1, $a2, $a1
	dsll $a0, $a0, 0xf
	or $a0, $a0, $a1
	or $v1, $a0, $v1
	b .L001ed810
	 sd $v1, 0x30($s1)
	addiu $a0, $zero, 0x47
	dsll32 $v1, $s4, 0x0
	sd $a0, 0x38($s1)
	lui $at, %hi(screen_filter_blur_dest_alpha_test_is_enabled)
	lbu $a1, %lo(screen_filter_blur_dest_alpha_test_is_enabled)($at)
	dsra32 $v1, $v1, 0x0
	dsll $v1, $v1, 0x4
	ori $a2, $v1, 0xa
	lui $v1, 0x5
	lui $at, %hi(screen_filter_blur_dest_alpha_test_mode)
	dsll $a1, $a1, 0xe
	lbu $a0, %lo(screen_filter_blur_dest_alpha_test_mode)($at)
	or $a1, $a2, $a1
	dsll $a0, $a0, 0xf
	or $a0, $a0, $a1
	or $v1, $a0, $v1
	b .L001ed810
	 sd $v1, 0x30($s1)
	addiu $a0, $zero, 0x47
	dsll32 $v1, $s4, 0x0
	sd $a0, 0x38($s1)
	lui $at, %hi(screen_filter_blur_dest_alpha_test_is_enabled)
	lbu $a1, %lo(screen_filter_blur_dest_alpha_test_is_enabled)($at)
	dsra32 $v1, $v1, 0x0
	dsll $v1, $v1, 0x4
	ori $a2, $v1, 0xd
	lui $v1, 0x3
	lui $at, %hi(screen_filter_blur_dest_alpha_test_mode)
	dsll $a1, $a1, 0xe
	lbu $a0, %lo(screen_filter_blur_dest_alpha_test_mode)($at)
	or $a1, $a2, $a1
	dsll $a0, $a0, 0xf
	or $a0, $a0, $a1
	or $v1, $a0, $v1
	b .L001ed810
	 sd $v1, 0x30($s1)
	addiu $a0, $zero, 0x47
	dsll32 $v1, $s4, 0x0
	sd $a0, 0x38($s1)
	lui $at, %hi(screen_filter_blur_dest_alpha_test_is_enabled)
	lbu $a1, %lo(screen_filter_blur_dest_alpha_test_is_enabled)($at)
	dsra32 $v1, $v1, 0x0
	dsll $v1, $v1, 0x4
	ori $a2, $v1, 0xd
	lui $v1, 0x5
	lui $at, %hi(screen_filter_blur_dest_alpha_test_mode)
	dsll $a1, $a1, 0xe
	lbu $a0, %lo(screen_filter_blur_dest_alpha_test_mode)($at)
	or $a1, $a2, $a1
	dsll $a0, $a0, 0xf
	or $a0, $a0, $a1
	or $v1, $a0, $v1
	b .L001ed810
	 sd $v1, 0x30($s1)
.L001ed784:
	addiu $a0, $zero, 0x47
	dsll32 $v1, $s4, 0x0
	sd $a0, 0x38($s1)
	lui $at, %hi(screen_filter_blur_dest_alpha_test_is_enabled)
	lbu $a1, %lo(screen_filter_blur_dest_alpha_test_is_enabled)($at)
	dsra32 $v1, $v1, 0x0
	dsll $v1, $v1, 0x4
	ori $a2, $v1, 0x7
	lui $v1, 0x3
	lui $at, %hi(screen_filter_blur_dest_alpha_test_mode)
	dsll $a1, $a1, 0xe
	lbu $a0, %lo(screen_filter_blur_dest_alpha_test_mode)($at)
	or $a1, $a2, $a1
	dsll $a0, $a0, 0xf
	or $a0, $a0, $a1
	or $v1, $a0, $v1
	b .L001ed810
	 sd $v1, 0x30($s1)
	addiu $a0, $zero, 0x47
	dsll32 $v1, $s4, 0x0
	sd $a0, 0x38($s1)
	lui $at, %hi(screen_filter_blur_dest_alpha_test_is_enabled)
	lbu $a1, %lo(screen_filter_blur_dest_alpha_test_is_enabled)($at)
	dsra32 $v1, $v1, 0x0
	dsll $v1, $v1, 0x4
	ori $a2, $v1, 0x7
	lui $v1, 0x5
	lui $at, %hi(screen_filter_blur_dest_alpha_test_mode)
	dsll $a1, $a1, 0xe
	lbu $a0, %lo(screen_filter_blur_dest_alpha_test_mode)($at)
	or $a1, $a2, $a1
	dsll $a0, $a0, 0xf
	or $a0, $a0, $a1
	or $v1, $a0, $v1
	sd $v1, 0x30($s1)
.L001ed810:
	dsll32 $v1, $s7, 0x0
	addiu $a0, $zero, 0x4e
	dsra32 $v1, $v1, 0x0
	sd $a0, 0x48($s1)
	dsll32 $v1, $v1, 0x0
	addiu $t0, $zero, 0x60
	ori $a1, $v1, 0x64
	addiu $a3, $zero, 0x14
	addiu $v1, $zero, 0x1
	addiu $s0, $s0, 0x9
	dsll32 $a2, $v1, 0x0
	lui $v1, 0x3a00
	ori $a0, $v1, 0x1c0
	or $a0, $a0, $a2
	addiu $v1, $sp, 0x100
	sd $a0, 0x40($s1)
	addiu $a2, $zero, 0x42
	lq $t1, 0x0($v1)
	addiu $a0, $zero, 0x8
	sq $t1, 0x50($s1)
	addiu $v1, $zero, 0x5
	sd $t0, 0x60($s1)
	sd $a3, 0x68($s1)
	sd $a2, 0x78($s1)
	sd $a1, 0x70($s1)
	sd $a0, 0x88($s1)
	beq $s2, $zero, .L001edf60
	 sd $v1, 0x80($s1)
	bgez $s2, .L001ed890
	 sra $t1, $s2, 0x1
	addiu $v1, $s2, 0x1
	sra $t1, $v1, 0x1
.L001ed890:
	andi $v1, $s2, 0x1
	beq $v1, $zero, .L001ed9a8
	 sll $a0, $s6, 0x2
	slt $at, $zero, $s2
	beq $at, $zero, .L001eda28
	 daddu $v1, $zero, $zero
	slti $at, $s2, 0x9
	bne $at, $zero, .L001ed970
	 addiu $a1, $s2, -0x8
	daddu $a2, $zero, $zero
.L001ed8b8:
	subu $a3, $v1, $t1
	addiu $t2, $v1, 0x1
	mult $t4, $a0, $a3
	subu $t3, $t2, $t1
	addu $t0, $a2, $sp
	addiu $t2, $v1, 0x2
	subu $t2, $t2, $t1
	mult1 $t3, $a0, $t3
	addiu $a2, $a2, 0x10
	mult $t5, $a0, $t2
	addiu $a3, $t0, 0x180
	addiu $t0, $t0, 0x190
	sh $t4, 0x0($a3)
	sh $t4, 0x0($t0)
	sh $t3, 0x2($a3)
	addiu $t2, $v1, 0x3
	sh $t3, 0x2($t0)
	subu $t2, $t2, $t1
	sh $t5, 0x4($a3)
	mult1 $t3, $a0, $t2
	sh $t5, 0x4($t0)
	addiu $t2, $v1, 0x4
	sh $t3, 0x6($a3)
	subu $t2, $t2, $t1
	sh $t3, 0x6($t0)
	mult $t4, $a0, $t2
	addiu $t2, $v1, 0x5
	sh $t4, 0x8($a3)
	subu $t3, $t2, $t1
	sh $t4, 0x8($t0)
	addiu $t2, $v1, 0x6
	mult1 $t3, $a0, $t3
	subu $t2, $t2, $t1
	sh $t3, 0xa($a3)
	mult $t5, $a0, $t2
	sh $t3, 0xa($t0)
	addiu $t2, $v1, 0x7
	sh $t5, 0xc($a3)
	subu $t2, $t2, $t1
	sh $t5, 0xc($t0)
	mult1 $t2, $a0, $t2
	addiu $v1, $v1, 0x8
	sh $t2, 0xe($a3)
	slt $a3, $v1, $a1
	bne $a3, $zero, .L001ed8b8
	 sh $t2, 0xe($t0)
.L001ed970:
	slt $at, $v1, $s2
	beq $at, $zero, .L001eda28
	 sll $a3, $v1, 0x1
.L001ed97c:
	subu $a1, $v1, $t1
	addu $a2, $a3, $sp
	mult $t0, $a0, $a1
	addiu $v1, $v1, 0x1
	addiu $a3, $a3, 0x2
	sh $t0, 0x180($a2)
	slt $a1, $v1, $s2
	bne $a1, $zero, .L001ed97c
	 sh $t0, 0x190($a2)
	b .L001eda28
	 nop
.L001ed9a8:
	slt $at, $zero, $s2
	beq $at, $zero, .L001eda28
	 daddu $t2, $zero, $zero
	daddu $t0, $zero, $zero
	addiu $a3, $a0, 0x1
.L001ed9bc:
	slt $at, $t2, $t1
	beq $at, $zero, .L001ed9ec
	 subu $a1, $t2, $t1
	sra $v1, $a0, 0x1
	bgez $a0, .L001ed9d8
	 mult $a1, $a0, $a1
	sra $v1, $a3, 0x1
.L001ed9d8:
	subu $a1, $a1, $v1
	addu $v1, $t0, $sp
	sh $a1, 0x180($v1)
	b .L001eda14
	 sh $a1, 0x190($v1)
.L001ed9ec:
	nop
	bgez $a0, .L001ed9fc
	 sra $a2, $a0, 0x1
	sra $a2, $a3, 0x1
.L001ed9fc:
	subu $a1, $t2, $t1
	addu $v1, $t0, $sp
	mult $a1, $a0, $a1
	addu $a1, $a2, $a1
	sh $a1, 0x180($v1)
	sh $a1, 0x190($v1)
.L001eda14:
	nop
	addiu $t2, $t2, 0x1
	slt $v1, $t2, $s2
	bne $v1, $zero, .L001ed9bc
	 addiu $t0, $t0, 0x2
.L001eda28:
	sll $v1, $s2, 0x2
	addu $v1, $v1, $s2
	sll $a0, $s0, 0x4
	sll $v1, $v1, 0x1
	lui $a1, 0x1000
	addu $v1, $v1, $s2
	addu $a0, $s1, $a0
	mult $a2, $s2, $v1
	slt $at, $zero, $s2
	addiu $s0, $s0, 0x1
	daddu $t1, $zero, $zero
	or $a1, $a2, $a1
	lui $v1, 0x5000
	sw $a1, 0x0($a0)
	or $v1, $a2, $v1
	sw $zero, 0x4($a0)
	sw $zero, 0x8($a0)
	beq $at, $zero, .L001edd88
	 sw $v1, 0xc($a0)
	sll $t9, $s0, 0x4
	daddu $s3, $zero, $zero
	lui $v1, 0xa0ab
	ori $a1, $zero, 0x8001
	ori $a0, $v1, 0x4000
	addiu $v1, $zero, 0x53
	dsll32 $a2, $a0, 0x0
	dsll32 $a0, $v1, 0x0
	or $v1, $a1, $a2
	sq $v1, 0xc0($sp)
	lui $v1, 0x531e
	ori $v1, $v1, 0xeeee
	or $v1, $v1, $a0
	sq $v1, 0xb0($sp)
	addiu $v1, $zero, 0x80
.L001edab0:
	slt $at, $zero, $s2
	beq $at, $zero, .L001edd78
	 daddu $t0, $zero, $zero
	daddu $t5, $zero, $zero
	daddu $t8, $t9, $zero
	addu $a0, $s3, $sp
	sq $a0, 0xd0($sp)
.L001edacc:
	nop
	lq $a3, 0xd0($sp)
	lw $a0, 0xe0($sp)
	lui $at, %hi(D_01f1d3c0)
	addu $t2, $t5, $sp
	lw $t6, %lo(D_01f1d3c0)($at)
	lh $t4, 0x190($a3)
	sll $a1, $a0, 0x4
	addu $a2, $a1, $sp
	xori $a0, $a0, 0x1
	addiu $s4, $a2, 0x100
	addiu $a2, $a2, 0x120
	lh $a3, 0x180($t2)
	srav $t2, $t4, $a0
	srav $t7, $a3, $a0
	addiu $t3, $t2, 0x7fff
	ori $t2, $zero, 0x8000
	addiu $t3, $t3, 0x1
	beq $t6, $zero, .L001edbc4
	 addu $t2, $t7, $t2
	beq $a0, $zero, .L001edbc4
	 nop
	bgez $a3, .L001edb34
	 sra $t2, $a3, 0x1
	addiu $a0, $a3, 0x1
	sra $t2, $a0, 0x1
.L001edb34:
	slt $t7, $t2, $zero
	sub $t6, $zero, $t2
	movn $t2, $t6, $t7
	slti $at, $t2, 0x10
	beq $at, $zero, .L001edb50
	 nop
	addiu $t2, $zero, 0x10
.L001edb50:
	sll $a3, $a3, 0x0
	beq $a3, $zero, .L001edb68
	 nop
	bltzl $a3, .L001edb68
	 addi $a3, $zero, -0x1
	addi $a3, $zero, 0x1
.L001edb68:
	mult $t2, $t2, $a3
	bgez $t4, .L001edb7c
	 sra $a3, $t4, 0x1
	addiu $a0, $t4, 0x1
	sra $a3, $a0, 0x1
.L001edb7c:
	slt $t7, $a3, $zero
	sub $t6, $zero, $a3
	movn $a3, $t6, $t7
	slti $at, $a3, 0x10
	beq $at, $zero, .L001edb98
	 nop
	addiu $a3, $zero, 0x10
.L001edb98:
	sll $t4, $t4, 0x0
	beq $t4, $zero, .L001edbb0
	 nop
	bltzl $t4, .L001edbb0
	 addi $t4, $zero, -0x1
	addi $t4, $zero, 0x1
.L001edbb0:
	mult $a3, $a3, $t4
	addiu $a0, $t2, 0x7fff
	addiu $t2, $a0, 0x1
	addiu $a0, $a3, 0x7fff
	addiu $t3, $a0, 0x1
.L001edbc4:
	nop
	addu $s5, $a1, $sp
	lbu $a0, 0x2($a2)
	addiu $a1, $s0, 0x2
	sll $a1, $a1, 0x4
	addiu $t4, $s0, 0x3
	addu $t6, $s1, $a1
	addu $s6, $s1, $t8
	addiu $a1, $s0, 0x4
	addiu $a3, $s0, 0x1
	sll $t4, $t4, 0x4
	sll $t7, $a1, 0x4
	addu $a1, $s1, $t4
	sll $a3, $a3, 0x4
	andi $a0, $a0, 0x3f
	addu $a3, $s1, $a3
	sll $t4, $a0, 0x9
	addiu $s8, $s5, 0x140
	addu $a0, $s1, $t7
	addiu $t0, $t0, 0x1
	lq $t7, 0xc0($sp)
	addiu $t8, $t8, 0xb0
	addiu $t9, $t9, 0xb0
	addiu $t5, $t5, 0x2
	sd $t7, 0x0($s6)
	lq $t7, 0xb0($sp)
	sd $t7, 0x8($s6)
	addiu $t7, $s5, 0x160
	subu $s6, $t2, $t4
	sq $t7, 0xa0($sp)
	dsll32 $s6, $s6, 0x0
	lq $a2, 0x0($a2)
	addiu $t7, $s0, 0x5
	sll $s5, $t7, 0x4
	dsra32 $s6, $s6, 0x0
	addiu $t7, $s0, 0x6
	addu $s7, $s1, $s5
	sll $t7, $t7, 0x4
	addiu $s5, $s0, 0x7
	sll $s5, $s5, 0x4
	addu $t7, $s1, $t7
	addu $s5, $s1, $s5
	sq $a2, 0x0($a3)
	addu $a2, $t2, $t4
	addiu $a3, $zero, 0x3f
	addu $t2, $t3, $t4
	sd $a3, 0x8($t6)
	dsll32 $t2, $t2, 0x0
	dsll32 $a2, $a2, 0x0
	dsra32 $t2, $t2, 0x0
	dsra32 $a2, $a2, 0x0
	dsll32 $t2, $t2, 0x0
	sd $zero, 0x0($t6)
	or $a2, $a2, $t2
	subu $a3, $t3, $t4
	lq $t2, 0x0($s4)
	addiu $t6, $s0, 0xa
	dsll32 $a3, $a3, 0x0
	addiu $t3, $s0, 0x8
	addiu $t4, $s0, 0x9
	dsra32 $a3, $a3, 0x0
	dsll32 $a3, $a3, 0x0
	sll $t3, $t3, 0x4
	sll $t4, $t4, 0x4
	sll $t6, $t6, 0x4
	or $a3, $s6, $a3
	addu $t3, $s1, $t3
	sq $t2, 0x0($a1)
	addu $t4, $s1, $t4
	addu $a1, $s1, $t6
	lw $t2, 0xe0($sp)
	lq $t6, 0x0($s8)
	addiu $s0, $s0, 0xb
	xori $t2, $t2, 0x1
	sw $t2, 0xe0($sp)
	sq $t6, 0x0($a0)
	slt $t2, $t0, $s2
	lq $a0, 0xa0($sp)
	lq $a0, 0x0($a0)
	sq $a0, 0x0($s7)
	sw $v1, 0x0($t7)
	addiu $a0, $zero, 0x10
	sw $v1, 0x4($t7)
	sw $v1, 0x8($t7)
	sw $v1, 0xc($t7)
	sd $zero, 0x0($s5)
	sd $zero, 0x8($s5)
	sd $a3, 0x0($t3)
	sd $a0, 0x8($t3)
	lbu $a3, 0x3($s4)
	ld $a0, 0x0($s4)
	dsll32 $a3, $a3, 0x1a
	dsrl32 $t3, $a3, 0x1c
	dsll $a3, $a0, 0x1e
	addiu $a0, $zero, 0x1
	dsrl32 $a3, $a3, 0x1c
	sllv $a0, $a0, $t3
	sll $t3, $a0, 0x4
	addiu $a0, $zero, 0x1
	sllv $a0, $a0, $a3
	sll $a0, $a0, 0x4
	dsll32 $a0, $a0, 0x0
	or $a0, $t3, $a0
	sd $a0, 0x0($t4)
	sd $zero, 0x8($t4)
	addiu $a0, $zero, 0x10
	sd $a2, 0x0($a1)
	bne $t2, $zero, .L001edacc
	 sd $a0, 0x8($a1)
.L001edd78:
	addiu $t1, $t1, 0x1
	slt $a0, $t1, $s2
	bne $a0, $zero, .L001edab0
	 addiu $s3, $s3, 0x2
.L001edd88:
	lw $v1, 0xe0($sp)
	addiu $t3, $zero, 0x1
	bne $v1, $t3, .L001edf60
	 nop
	sll $v1, $v1, 0x4
	lui $a0, 0x1000
	sll $a1, $s0, 0x4
	addu $v1, $v1, $sp
	ori $t4, $a0, 0xb
	addu $t2, $s1, $a1
	addiu $a0, $v1, 0x120
	lui $a1, 0x5000
	lbu $t6, 0x2($a0)
	ori $t1, $a1, 0xb
	lui $a1, 0xa0ab
	ori $a2, $zero, 0x8001
	ori $a1, $a1, 0x4000
	addiu $t5, $v1, 0x100
	dsll32 $a3, $a1, 0x0
	ori $s2, $zero, 0x8000
	addiu $a1, $s0, 0x1
	or $t0, $a2, $a3
	sll $a2, $a1, 0x4
	sw $t4, 0x0($t2)
	andi $a1, $t6, 0x3f
	sll $t4, $a1, 0x9
	addu $a3, $s1, $a2
	addiu $a1, $zero, 0x53
	sw $zero, 0x4($t2)
	dsll32 $a2, $a1, 0x0
	sw $zero, 0x8($t2)
	sw $t1, 0xc($t2)
	lui $a1, 0x531e
	ori $a1, $a1, 0xeeee
	sd $t0, 0x0($a3)
	or $a2, $a1, $a2
	addiu $t1, $v1, 0x140
	sd $a2, 0x8($a3)
	addiu $a1, $s0, 0x2
	lq $a3, 0x0($a0)
	sll $a1, $a1, 0x4
	addu $t0, $s1, $a1
	addiu $a2, $zero, 0x3f
	addiu $a0, $s0, 0x3
	sq $a3, 0x0($t0)
	sll $a1, $a0, 0x4
	addiu $a3, $v1, 0x160
	addu $a1, $a1, $s1
	addiu $a0, $s0, 0x4
	sd $a2, 0x8($a1)
	sll $a0, $a0, 0x4
	sd $zero, 0x0($a1)
	addu $t7, $s1, $a0
	lq $t6, 0x0($t5)
	addiu $a0, $s0, 0x5
	sll $a0, $a0, 0x4
	addiu $v1, $s0, 0x6
	addu $t2, $s1, $a0
	sll $v1, $v1, 0x4
	addu $t0, $s1, $v1
	addiu $a0, $s0, 0x7
	addiu $v1, $s0, 0x8
	sll $a0, $a0, 0x4
	sll $v1, $v1, 0x4
	addu $a1, $s1, $a0
	sq $t6, 0x0($t7)
	addu $a0, $s1, $v1
	subu $t6, $s2, $t4
	lq $t1, 0x0($t1)
	dsll32 $t7, $t6, 0x0
	addiu $v1, $s0, 0x9
	sll $t6, $v1, 0x4
	addiu $a2, $zero, 0x80
	addiu $v1, $t4, 0x7fff
	addu $s2, $s1, $t6
	addiu $v1, $v1, 0x1
	dsra32 $t7, $t7, 0x0
	dsll32 $t6, $v1, 0x0
	dsra32 $t6, $t6, 0x0
	sq $t1, 0x0($t2)
	dsll32 $t4, $t6, 0x0
	dsll32 $v1, $t7, 0x0
	or $t1, $t6, $t4
	or $s3, $t7, $v1
	lq $t4, 0x0($a3)
	addiu $t7, $s0, 0xa
	addiu $v1, $zero, 0x10
	sq $t4, 0x0($t0)
	sll $a3, $t7, 0x4
	sw $a2, 0x0($a1)
	addu $t2, $s1, $a3
	sw $a2, 0x4($a1)
	addiu $a3, $s0, 0xb
	sw $a2, 0x8($a1)
	sll $a3, $a3, 0x4
	sw $a2, 0xc($a1)
	addu $a3, $s1, $a3
	sd $zero, 0x0($a0)
	addiu $s0, $s0, 0xc
	sd $zero, 0x8($a0)
	sd $s3, 0x0($s2)
	sd $v1, 0x8($s2)
	ld $a0, 0x0($t5)
	lbu $a1, 0x3($t5)
	dsll $a0, $a0, 0x1e
	dsll32 $a1, $a1, 0x1a
	dsrl32 $a0, $a0, 0x1c
	dsrl32 $a1, $a1, 0x1c
	sllv $a0, $t3, $a0
	sllv $a1, $t3, $a1
	sll $a0, $a0, 0x4
	sll $a1, $a1, 0x4
	dsll32 $a0, $a0, 0x0
	or $a0, $a1, $a0
	sd $a0, 0x0($t2)
	sd $zero, 0x8($t2)
	sd $t1, 0x0($a3)
	sd $v1, 0x8($a3)
.L001edf60:
	sll $v1, $s0, 0x4
	lui $a0, 0x7000
	addu $a1, $s1, $v1
	addiu $v1, $s0, 0x1
	sw $a0, 0x0($a1)
	sll $v1, $v1, 0x4
	sw $zero, 0x4($a1)
	addu $a0, $s1, $v1
	sd $zero, 0x8($a1)
	lw $v1, 0xf0($sp)
	sw $a0, 0x0($v1)
	ld $ra, 0x90($sp)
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
	 addiu $sp, $sp, 0x1a0
