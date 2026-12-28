/* FUN_002082a0, 328 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl htci_parse_file_list
htci_parse_file_list:
	addiu $sp, $sp, -0x50
	sd $s0, 0x0($sp)
	daddu $s0, $zero, $zero
	sd $s2, 0x10($sp)
	daddu $s2, $a1, $zero
	sd $s3, 0x18($sp)
	daddu $s3, $zero, $zero
	sd $s4, 0x20($sp)
	daddu $s4, $a2, $zero
	sd $s5, 0x28($sp)
	daddu $s5, $a3, $zero
	sd $s7, 0x38($sp)
	daddu $s7, $a0, $zero
	sd $s1, 0x8($sp)
	sd $s6, 0x30($sp)
	sd $s8, 0x40($sp)
	sd $ra, 0x48($sp)
	lb $v0, 0x0($s2)
	beq $v0, $zero, .L00208390
	 daddu $a0, $zero, $zero
	sll $v0, $s4, 0x3
	addiu $s6, $zero, 0x2f
	addu $s1, $v0, $s7
	addiu $s8, $zero, 0xd
	lb $v0, 0x0($a1)
	nop
.L00208308:
	addiu $a2, $zero, 0x5c
	bne $v0, $a2, .L0020831c
	 lbu $v1, 0x0($a1)
	sb $s6, 0x0($a1)
	daddu $v1, $s6, $zero
.L0020831c:
	sll $v0, $v1, 0x18
	addiu $v1, $zero, 0xa
	sra $v0, $v0, 0x18
	beq $v0, $v1, .L0020833c
	 addiu $v1, $a1, -0x1
	bne $v0, $zero, .L00208378
	 addiu $a2, $s0, 0x1
	addiu $v1, $a1, -0x1
.L0020833c:
	lb $v0, 0x0($v1)
	bne $v0, $s8, .L0020834c
	 subu $a2, $s0, $a0
	sb $zero, 0x0($v1)
.L0020834c:
	addu $a1, $s2, $a0
	jal FUN_001104b0
	 daddu $a0, $s1, $zero
	addiu $a2, $s0, 0x1
	addu $v0, $s5, $s1
	addiu $s3, $s3, 0x1
	daddu $a0, $a2, $zero
	beq $s3, $s4, .L00208390
	 addiu $s1, $v0, 0x1
	b .L0020837c
	 daddu $s0, $a2, $zero
.L00208378:
	daddu $s0, $a2, $zero
.L0020837c:
	addu $v0, $s2, $s0
	daddu $a1, $v0, $zero
	lb $v1, 0x0($a1)
	bnel $v1, $zero, .L00208308
	 lb $v0, 0x0($a1)
.L00208390:
	lui $v0, %hi(D_0037a8f0)
	addiu $v0, $v0, %lo(D_0037a8f0)
	lw $v1, 0x0($v0)
	bnel $v1, $zero, .L002083b8
	 daddu $v0, $s3, $zero
	sw $s5, 0xc($v0)
	sw $s7, 0x0($v0)
	sw $s4, 0x8($v0)
	sw $s3, 0x4($v0)
	daddu $v0, $s3, $zero
.L002083b8:
	ld $s0, 0x0($sp)
	ld $s1, 0x8($sp)
	ld $s2, 0x10($sp)
	ld $s3, 0x18($sp)
	ld $s4, 0x20($sp)
	ld $s5, 0x28($sp)
	ld $s6, 0x30($sp)
	ld $s7, 0x38($sp)
	ld $s8, 0x40($sp)
	ld $ra, 0x48($sp)
	jr $ra
	 addiu $sp, $sp, 0x50
