/* FUN_00109140, 500 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00109140
FUN_00109140:
	addiu $sp, $sp, -0x40
	lui $a0, %hi(D_003bb1b0)
	sd $s2, 0x20($sp)
	addiu $a0, $a0, %lo(D_003bb1b0)
	sd $s1, 0x10($sp)
	lui $s2, %hi(D_00349c00)
	sd $s0, 0x0($sp)
	sd $ra, 0x30($sp)
	addiu $s0, $s2, %lo(D_00349c00)
	lw $a1, %lo(D_00349c00)($s2)
	lw $a3, 0x4($s0)
	lw $t1, 0x8($s0)
	daddu $a2, $a1, $zero
	addu $a3, $a1, $a3
	addu $t1, $a3, $t1
	daddu $t0, $a3, $zero
	addiu $a1, $a1, -0x1
	addiu $t1, $t1, -0x1
	jal FUN_00102ac8
	 addiu $a3, $a3, -0x1
	mtc0 $zero, $6
	sync.p
	lw $s1, %lo(D_00349c00)($s2)
	slti $v0, $s1, 0x31
	bne $v0, $zero, .L001091bc
	 daddu $t9, $zero, $zero
	lui $a0, %hi(D_003bb1e8)
	jal FUN_00102ac8
	 addiu $a0, $a0, %lo(D_003bb1e8)
	jal FUN_00109d10
	 addiu $a0, $zero, 0x1
.L001091bc:
	slt $v0, $t9, $s1
	beq $v0, $zero, .L001091f8
	 lw $s0, 0x10($s0)
	lw $a1, 0x0($s0)
	nop
.L001091d0:
	daddu $a0, $t9, $zero
	lw $a2, 0x4($s0)
	lw $a3, 0x8($s0)
	lw $t0, 0xc($s0)
	jal FUN_00109060
	 addiu $s0, $s0, 0x10
	addiu $t9, $t9, 0x1
	slt $v0, $t9, $s1
	bnel $v0, $zero, .L001091d0
	 lw $a1, 0x0($s0)
.L001091f8:
	addiu $s0, $s2, %lo(D_00349c00)
	lw $v0, 0x4($s0)
	addu $s1, $t9, $v0
	slti $v1, $s1, 0x31
	bne $v1, $zero, .L00109228
	 slt $v0, $t9, $s1
	lui $a0, %hi(D_003bb200)
	jal FUN_00102ac8
	 addiu $a0, $a0, %lo(D_003bb200)
	jal FUN_00109d10
	 addiu $a0, $zero, 0x1
	slt $v0, $t9, $s1
.L00109228:
	beq $v0, $zero, .L00109260
	 lw $s0, 0x14($s0)
	lw $a1, 0x0($s0)
	nop
.L00109238:
	daddu $a0, $t9, $zero
	lw $a2, 0x4($s0)
	lw $a3, 0x8($s0)
	lw $t0, 0xc($s0)
	jal FUN_00109060
	 addiu $s0, $s0, 0x10
	addiu $t9, $t9, 0x1
	slt $v0, $t9, $s1
	bnel $v0, $zero, .L00109238
	 lw $a1, 0x0($s0)
.L00109260:
	addiu $s0, $s2, %lo(D_00349c00)
	sw $t9, 0xc($s0)
	mtc0 $t9, $6
	sync.p
	lw $v0, 0x8($s0)
	blezl $v0, .L001092dc
	 daddu $s0, $t9, $zero
	addu $s1, $t9, $v0
	slti $v0, $s1, 0x31
	bne $v0, $zero, .L001092a4
	 slt $v0, $t9, $s1
	lui $a0, %hi(D_003bb218)
	jal FUN_00102ac8
	 addiu $a0, $a0, %lo(D_003bb218)
	jal FUN_00109d10
	 addiu $a0, $zero, 0x1
	slt $v0, $t9, $s1
.L001092a4:
	beq $v0, $zero, .L001092d8
	 lw $s0, 0x18($s0)
	lw $a1, 0x0($s0)
.L001092b0:
	daddu $a0, $t9, $zero
	lw $a2, 0x4($s0)
	lw $a3, 0x8($s0)
	lw $t0, 0xc($s0)
	jal FUN_00109060
	 addiu $s0, $s0, 0x10
	addiu $t9, $t9, 0x1
	slt $v0, $t9, $s1
	bnel $v0, $zero, .L001092b0
	 lw $a1, 0x0($s0)
.L001092d8:
	daddu $s0, $t9, $zero
.L001092dc:
	slti $v0, $s0, 0x30
	beq $v0, $zero, .L00109318
	 sll $t9, $t9, 0xd
	lui $v0, 0xe000
	addu $s1, $t9, $v0
.L001092f0:
	daddu $a0, $s0, $zero
	daddu $a2, $s1, $zero
	daddu $a1, $zero, $zero
	daddu $a3, $zero, $zero
	daddu $t0, $zero, $zero
	jal FUN_00109060
	 addiu $s0, $s0, 0x1
	slti $v0, $s0, 0x30
	bne $v0, $zero, .L001092f0
	 addiu $s1, $s1, 0x2000
.L00109318:
	ld $ra, 0x30($sp)
	daddu $v0, $t9, $zero
	ld $s2, 0x20($sp)
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x40
