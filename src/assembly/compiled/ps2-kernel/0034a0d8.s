/* FUN_0034a0d8, 484 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_exec_ps2
kernel_exec_ps2:
	addiu $sp, $sp, -0xb0
	lui $v0, 0x8007
	sd $s8, 0x90($sp)
	lui $v1, 0x8007
	sd $s7, 0x80($sp)
	addiu $s8, $zero, 0x10
	sd $s6, 0x70($sp)
	lui $s7, 0x8007
	sd $s5, 0x60($sp)
	lui $s6, 0x8007
	sd $s4, 0x50($sp)
	daddu $s5, $a0, $zero
	sd $s2, 0x30($sp)
	daddu $s4, $a2, $zero
	sd $s1, 0x20($sp)
	lui $s2, 0x8007
	sd $s0, 0x10($sp)
	addiu $s1, $zero, 0x4c
	lw $t0, 0x4728($v0)
	addiu $s0, $zero, 0x1
	sd $ra, 0xa0($sp)
	sw $a1, 0x0($sp)
	sd $s3, 0x40($sp)
	lw $s3, 0x0($t0)
	lw $v0, 0x4730($v1)
	sw $a3, 0x4($sp)
	jalr $v0
	 daddu $a0, $s3, $zero
	lui $v1, 0x8007
	daddu $a0, $s3, $zero
	lw $v0, 0x4734($v1)
	jalr $v0
	 daddu $a1, $zero, $zero
	nop
.L0034a160:
	lw $v0, 0x4748($s6)
	addu $v0, $s1, $v0
	lw $v0, 0x8($v0)
	beql $v0, $zero, .L0034a1b0
	 addiu $s0, $s0, 0x1
	beql $s0, $s3, .L0034a1b0
	 addiu $s0, $s0, 0x1
	bne $v0, $s8, .L0034a198
	 lw $v0, 0x4744($s7)
	lw $v0, 0x4740($s2)
	jalr $v0
	 daddu $a0, $s0, $zero
	b .L0034a1b0
	 addiu $s0, $s0, 0x1
.L0034a198:
	jalr $v0
	 daddu $a0, $s0, $zero
	lw $v0, 0x4740($s2)
	jalr $v0
	 daddu $a0, $s0, $zero
	addiu $s0, $s0, 0x1
.L0034a1b0:
	slti $v0, $s0, 0x100
	bne $v0, $zero, .L0034a160
	 addiu $s1, $s1, 0x4c
	lui $v1, 0x8007
	lw $v0, 0x473c($v1)
	jalr $v0
	 daddu $s0, $zero, $zero
	lui $v1, 0x8007
	lw $v0, 0x4738($v1)
	jalr $v0
	 nop
	lui $v1, 0x8007
	lw $v0, 0x472c($v1)
	jal FUN_000743c8
	 sw $zero, 0x0($v0)
	lui $v0, 0x8007
	blez $s4, .L0034a228
	 lw $a0, 0x4778($v0)
	lui $s1, 0x8007
	lw $a1, 0x4($sp)
.L0034a200:
	sll $v1, $s0, 0x2
	lw $v0, 0x4770($s1)
	addiu $s0, $s0, 0x1
	addu $v1, $v1, $a1
	jalr $v0
	 lw $a1, 0x0($v1)
	daddu $a0, $v0, $zero
	slt $v0, $s0, $s4
	bne $v0, $zero, .L0034a200
	 lw $a1, 0x4($sp)
.L0034a228:
	addiu $v0, $zero, 0x4c
	lui $v1, 0x8007
	mult $v0, $s3, $v0
	lw $a1, 0x4748($s6)
	lw $a0, 0x4778($v1)
	lui $v1, 0x8007
	lw $a2, 0x476c($v1)
	addu $v0, $v0, $a1
	sw $a0, 0x38($v0)
	lw $a1, 0x0($sp)
	sw $s4, 0x34($v0)
	sw $s5, 0xc($v0)
	sw $s5, 0x30($v0)
	sw $a1, 0x14($v0)
	sh $zero, 0x1a($v0)
	sh $zero, 0x18($v0)
	sw $zero, 0x24($v0)
	sw $zero, 0x1c($v0)
	jalr $a2
	 sw $zero, 0x20($v0)
	lui $v0, 0x8007
	lw $v1, 0x4768($v0)
	jalr $v1
	 nop
	daddu $v0, $s5, $zero
	ld $ra, 0xa0($sp)
	ld $s8, 0x90($sp)
	ld $s7, 0x80($sp)
	ld $s6, 0x70($sp)
	ld $s5, 0x60($sp)
	ld $s4, 0x50($sp)
	ld $s3, 0x40($sp)
	ld $s2, 0x30($sp)
	ld $s1, 0x20($sp)
	ld $s0, 0x10($sp)
	jr $ra
	 addiu $sp, $sp, 0xb0
