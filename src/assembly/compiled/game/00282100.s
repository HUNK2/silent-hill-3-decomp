/* FUN_00282100, 388 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl adxf_file_alloc
adxf_file_alloc:
	addiu $sp, $sp, -0x70
	sd $ra, 0x50($sp)
	sq $s4, 0x40($sp)
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	sq $s0, 0x0($sp)
	sw $a0, 0x60($sp)
	daddu $s0, $zero, $zero
	lui $at, %hi(adxf_file_pool)
	lw $v0, %lo(adxf_file_pool)($at)
	beq $v0, $zero, .L0028225c
	 nop
	daddu $s4, $zero, $zero
	lw $v0, 0x60($sp)
	beq $v0, $zero, .L00282168
	 nop
	lui $at, %hi(adxf_file_pool)
	lw $v0, %lo(adxf_file_pool)($at)
	lw $a0, 0x8($v0)
	jal thread_import_wait_sema
	 nop
	slt $s4, $v0, $zero
	xori $s4, $s4, 0x1
	b .L00282184
	 nop
.L00282168:
	lui $at, %hi(adxf_file_pool)
	lw $v0, %lo(adxf_file_pool)($at)
	lw $a0, 0x8($v0)
	jal thread_import_poll_sema
	 nop
	slt $s4, $v0, $zero
	xori $s4, $s4, 0x1
.L00282184:
	beq $s4, $zero, .L0028225c
	 nop
	lui $at, %hi(adxf_file_pool)
	lw $v0, %lo(adxf_file_pool)($at)
	lw $s2, 0xc($v0)
	lui $at, %hi(adxf_file_pool)
	lw $v0, %lo(adxf_file_pool)($at)
	lw $s3, 0x10($v0)
	lui $at, %hi(adxf_file_pool)
	lw $v0, %lo(adxf_file_pool)($at)
	lw $a0, 0x4($v0)
	jal thread_import_wait_sema
	 nop
	daddu $s1, $zero, $zero
	b .L00282234
	 nop
.L002821c4:
	lui $at, %hi(adxf_file_pool)
	lw $a0, %lo(adxf_file_pool)($at)
	sll $v0, $s1, 0x1
	addu $v0, $v0, $s1
	sll $v1, $v0, 0x4
	lw $v0, 0x14($a0)
	addu $s0, $v0, $v1
	lw $v0, 0x0($s0)
	bgez $v0, .L00282230
	 nop
	lw $v1, 0x10($s0)
	addiu $v0, $v1, 0x1
	sw $v0, 0x10($s0)
	sllv $v0, $v1, $s3
	addu $v0, $s1, $v0
	sw $v0, 0x0($s0)
	lw $v0, 0xc($s0)
	bgez $v0, .L00282228
	 nop
	addiu $a0, $zero, 0x1
	addiu $a1, $zero, 0x1
	daddu $a2, $zero, $zero
	jal thread_import_create_sema
	 nop
	sw $v0, 0xc($s0)
.L00282228:
	b .L00282244
	 nop
.L00282230:
	addiu $s1, $s1, 0x1
.L00282234:
	nop
	slt $v0, $s1, $s2
	bne $v0, $zero, .L002821c4
	 nop
.L00282244:
	nop
	lui $at, %hi(adxf_file_pool)
	lw $v0, %lo(adxf_file_pool)($at)
	lw $a0, 0x4($v0)
	jal thread_import_signal_sema
	 nop
.L0028225c:
	daddu $v0, $s0, $zero
	ld $ra, 0x50($sp)
	lq $s4, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	addiu $sp, $sp, 0x70
	jr $ra
	 nop
