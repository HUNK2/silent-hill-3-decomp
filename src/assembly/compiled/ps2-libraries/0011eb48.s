/* FUN_0011eb48, 972 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_parse_sequence_header
mpeg_parse_sequence_header:
	addiu $sp, $sp, -0x20
	addiu $a1, $zero, 0x20
	sd $s0, 0x0($sp)
	daddu $s0, $a0, $zero
	sd $ra, 0x10($sp)
	jal mpeg_get_bits
	 sw $zero, 0xd4($s0)
	daddu $v1, $v0, $zero
	srl $v0, $v1, 0x8
	andi $v0, $v0, 0xfff
	srl $v1, $v1, 0x14
	sw $v1, 0x124($s0)
	slti $a0, $v0, 0xaf1
	bne $a0, $zero, .L0011eb94
	 sw $v0, 0x128($s0)
	lui $a1, %hi(D_003bc098)
	daddu $a0, $s0, $zero
	jal mpeg_report_error
	 addiu $a1, $a1, %lo(D_003bc098)
.L0011eb94:
	daddu $a0, $s0, $zero
	jal mpeg_get_bits
	 addiu $a1, $zero, 0x1e
	daddu $v1, $v0, $zero
	daddu $a0, $s0, $zero
	srl $v0, $v1, 0x1
	addiu $a1, $zero, 0x1
	srl $v1, $v1, 0xc
	andi $v0, $v0, 0x3ff
	sw $v1, 0x134($s0)
	jal mpeg_get_bits
	 sw $v0, 0x138($s0)
	beq $v0, $zero, .L0011ebf0
	 sw $v0, 0x840($s0)
	jal mpeg_ipu_wait_idle
	 daddu $a0, $s0, $zero
	daddu $a0, $s0, $zero
	jal mpeg_ipu_send_command
	 lui $a1, 0x5000
	jal mpeg_ipu_wait_idle
	 daddu $a0, $s0, $zero
	b .L0011ec08
	 daddu $a0, $s0, $zero
.L0011ebf0:
	lui $a2, %hi(D_0034d040)
	daddu $a0, $s0, $zero
	addiu $a2, $a2, %lo(D_0034d040)
	jal mpeg_load_default_quant_matrix
	 lui $a1, 0x5000
	daddu $a0, $s0, $zero
.L0011ec08:
	jal mpeg_get_bits
	 addiu $a1, $zero, 0x1
	beq $v0, $zero, .L0011ec3c
	 sw $v0, 0x844($s0)
	jal mpeg_ipu_wait_idle
	 daddu $a0, $s0, $zero
	daddu $a0, $s0, $zero
	jal mpeg_ipu_send_command
	 lui $a1, 0x5800
	jal mpeg_ipu_wait_idle
	 daddu $a0, $s0, $zero
	b .L0011ec50
	 nop
.L0011ec3c:
	lui $a2, %hi(D_0034d080)
	daddu $a0, $s0, $zero
	addiu $a2, $a2, %lo(D_0034d080)
	jal mpeg_load_default_quant_matrix
	 lui $a1, 0x5800
.L0011ec50:
	jal mpeg_parse_extensions_user_data
	 daddu $a0, $s0, $zero
	lw $a0, 0x858($s0)
	ld $ra, 0x10($sp)
	ld $s0, 0x0($sp)
	j .L0011ec70
	 addiu $sp, $sp, 0x20
	nop
.L0011ec70:
	addiu $sp, $sp, -0xf0
	daddu $a1, $a0, $zero
	sd $ra, 0xe0($sp)
	sd $s7, 0xc0($sp)
	sd $s6, 0xb0($sp)
	sd $s5, 0xa0($sp)
	sd $s4, 0x90($sp)
	sd $s3, 0x80($sp)
	sd $s2, 0x70($sp)
	sd $s1, 0x60($sp)
	sd $s0, 0x50($sp)
	sd $s8, 0xd0($sp)
	lw $s8, 0x40($a1)
	lw $a2, 0x848($s8)
	bnel $a2, $zero, .L0011ecd8
	 lw $v0, 0x124($s8)
	addiu $v0, $zero, 0x1
	addiu $v1, $zero, 0x3
	addiu $a0, $zero, 0x5
	sw $v1, 0x174($s8)
	sw $v0, 0x17c($s8)
	sw $a0, 0x144($s8)
	sw $v0, 0x13c($s8)
	sw $v0, 0x140($s8)
	sw $v0, 0x188($s8)
	lw $v0, 0x124($s8)
.L0011ecd8:
	addiu $v0, $v0, 0xf
	sra $v0, $v0, 0x4
	beq $a2, $zero, .L0011ed04
	 sw $v0, 0x12c($s8)
	lw $v0, 0x13c($s8)
	bne $v0, $zero, .L0011ed08
	 lw $v0, 0x128($s8)
	addiu $v0, $v0, 0x1f
	sra $v0, $v0, 0x5
	b .L0011ed10
	 sll $v0, $v0, 0x1
.L0011ed04:
	lw $v0, 0x128($s8)
.L0011ed08:
	addiu $v0, $v0, 0xf
	sra $v0, $v0, 0x4
.L0011ed10:
	sw $v0, 0x130($s8)
	sll $s6, $v0, 0x4
	lw $v0, 0x12c($s8)
	lw $v1, 0x0($a1)
	sll $s7, $v0, 0x4
	bne $s7, $v1, .L0011ed38
	 addiu $v0, $s8, 0x528
	lw $v0, 0x4($a1)
	beq $s6, $v0, .L0011eee8
	 addiu $v0, $s8, 0x528
.L0011ed38:
	sw $s6, 0x4($a1)
	addiu $s0, $zero, 0x180
	sw $s7, 0x0($a1)
	mult $s0, $s6, $s0
	sw $v0, 0x44($sp)
	addiu $s1, $s8, 0x108
	addiu $v0, $s8, 0x320
	daddu $a0, $s1, $zero
	sw $v0, 0x30($sp)
	addiu $s3, $s8, 0x1e8
	addiu $v0, $s8, 0x388
	mult $s0, $s7, $s0
	sw $v0, 0x34($sp)
	addiu $s4, $s8, 0x250
	addiu $v0, $s8, 0x3f0
	addiu $s5, $s8, 0x2b8
	sw $v0, 0x38($sp)
	sra $s2, $s6, 0x1
	addiu $v0, $s8, 0x458
	srl $s0, $s0, 0x8
	sw $v0, 0x3c($sp)
	addiu $v0, $s8, 0x4c0
	jal mpeg_arena_restore_mark
	 sw $v0, 0x40($sp)
	daddu $a0, $s8, $zero
	daddu $a1, $s1, $zero
	daddu $a2, $s0, $zero
	jal mpeg_arena_alloc
	 addiu $a3, $zero, 0x40
	sw $v0, 0xfc($s8)
	daddu $a0, $s8, $zero
	daddu $a1, $s1, $zero
	daddu $a2, $s0, $zero
	jal mpeg_arena_alloc
	 addiu $a3, $zero, 0x40
	sw $v0, 0x100($s8)
	daddu $a1, $s1, $zero
	daddu $a2, $s0, $zero
	daddu $a0, $s8, $zero
	jal mpeg_arena_alloc
	 addiu $a3, $zero, 0x40
	lw $t0, 0x34($sp)
	daddu $a0, $s3, $zero
	lw $t1, 0x38($sp)
	daddu $a1, $s4, $zero
	lw $t2, 0x3c($sp)
	daddu $a2, $s5, $zero
	lw $t3, 0x40($sp)
	sw $v0, 0x104($s8)
	lw $v0, 0x44($sp)
	lw $a3, 0x30($sp)
	sw $v0, 0x0($sp)
	lw $v0, 0xfc($s8)
	sw $v0, 0x8($sp)
	lw $v1, 0x100($s8)
	sw $v1, 0x10($sp)
	lw $v0, 0x104($s8)
	sw $s7, 0x20($sp)
	sw $s6, 0x28($sp)
	jal mpeg_init_frame_buffer_pointers
	 sw $v0, 0x18($sp)
	daddu $a0, $s3, $zero
	daddu $a1, $s7, $zero
	jal mpeg_set_picture_size
	 daddu $a2, $s6, $zero
	daddu $a0, $s4, $zero
	daddu $a1, $s7, $zero
	jal mpeg_set_picture_size
	 daddu $a2, $s6, $zero
	daddu $a0, $s5, $zero
	daddu $a1, $s7, $zero
	jal mpeg_set_picture_size
	 daddu $a2, $s6, $zero
	lw $a0, 0x30($sp)
	daddu $a1, $s7, $zero
	jal mpeg_set_picture_size
	 daddu $a2, $s2, $zero
	lw $a0, 0x34($sp)
	daddu $a1, $s7, $zero
	jal mpeg_set_picture_size
	 daddu $a2, $s2, $zero
	lw $a0, 0x38($sp)
	daddu $a1, $s7, $zero
	jal mpeg_set_picture_size
	 daddu $a2, $s2, $zero
	lw $a0, 0x3c($sp)
	daddu $a1, $s7, $zero
	jal mpeg_set_picture_size
	 daddu $a2, $s2, $zero
	lw $a0, 0x40($sp)
	daddu $a1, $s7, $zero
	jal mpeg_set_picture_size
	 daddu $a2, $s2, $zero
	daddu $a1, $s7, $zero
	daddu $a2, $s2, $zero
	lw $a0, 0x44($sp)
	ld $ra, 0xe0($sp)
	ld $s8, 0xd0($sp)
	ld $s7, 0xc0($sp)
	ld $s6, 0xb0($sp)
	ld $s5, 0xa0($sp)
	ld $s4, 0x90($sp)
	ld $s3, 0x80($sp)
	ld $s2, 0x70($sp)
	ld $s1, 0x60($sp)
	ld $s0, 0x50($sp)
	j mpeg_set_picture_size
	 addiu $sp, $sp, 0xf0
.L0011eee8:
	ld $ra, 0xe0($sp)
	ld $s8, 0xd0($sp)
	ld $s7, 0xc0($sp)
	ld $s6, 0xb0($sp)
	ld $s5, 0xa0($sp)
	ld $s4, 0x90($sp)
	ld $s3, 0x80($sp)
	ld $s2, 0x70($sp)
	ld $s1, 0x60($sp)
	ld $s0, 0x50($sp)
	jr $ra
	 addiu $sp, $sp, 0xf0
