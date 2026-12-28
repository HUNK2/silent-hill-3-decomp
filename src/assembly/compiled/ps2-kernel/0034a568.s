/* FUN_0034a568, 316 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_alarm_add
kernel_alarm_add:
	addiu $sp, $sp, -0x90
	lui $v0, 0xb000
	sd $s7, 0x70($sp)
	ori $v0, $v0, 0x1800
	sd $s6, 0x60($sp)
	daddu $s7, $a2, $zero
	sd $s5, 0x50($sp)
	daddu $s6, $a1, $zero
	sd $s3, 0x30($sp)
	lui $s5, 0x8007
	sd $ra, 0x80($sp)
	andi $s3, $a0, 0xffff
	sd $s2, 0x20($sp)
	sd $s1, 0x10($sp)
	sd $s0, 0x0($sp)
	sd $s4, 0x40($sp)
	lw $v1, 0x6700($s5)
	lw $s4, 0x0($v0)
	slti $v1, $v1, 0x40
	bne $v1, $zero, .L0034a5d8
	 addu $s3, $s3, $s4
	b .L0034a678
	 addiu $v0, $zero, -0x1
.L0034a5c4:
	daddu $s2, $v1, $zero
	dsllv $v0, $v0, $v1
	or $v0, $a0, $v0
	b .L0034a608
	 sd $v0, 0x6708($a1)
.L0034a5d8:
	lui $a1, 0x8007
	daddu $v1, $zero, $zero
	ld $a0, 0x6708($a1)
	dsrlv $v0, $a0, $v1
.L0034a5e8:
	andi $v0, $v0, 0x1
	beq $v0, $zero, .L0034a5c4
	 addiu $v0, $zero, 0x1
	addiu $v1, $v1, 0x1
	slti $v0, $v1, 0x40
	bne $v0, $zero, .L0034a5e8
	 dsrlv $v0, $a0, $v1
	addiu $s2, $zero, -0x1
.L0034a608:
	bltz $s2, .L0034a678
	 daddu $v0, $s2, $zero
	daddu $s1, $gp, $zero
	daddu $a1, $s3, $zero
	jal FUN_00076058
	 daddu $a0, $s4, $zero
	addiu $a0, $zero, 0x14
	lui $t0, 0x8007
	mult $v0, $v0, $a0
	addiu $v1, $t0, 0x6740
	lw $a1, 0x6700($s5)
	addiu $s0, $v1, 0x4
	addiu $a1, $a1, 0x1
	addu $a0, $v0, $v1
	addu $a3, $v1, $v0
	addu $s0, $v0, $s0
	sh $s4, 0x2($a0)
	sh $s3, 0x0($a0)
	daddu $a2, $a3, $zero
	sw $s2, 0x0($s0)
	daddu $v1, $a2, $zero
	sw $s1, 0x10($a3)
	lhu $a0, 0x6740($t0)
	sw $s6, 0x8($a2)
	sw $s7, 0xc($v1)
	jal FUN_00076460
	 sw $a1, 0x6700($s5)
	lw $v0, 0x0($s0)
.L0034a678:
	ld $ra, 0x80($sp)
	ld $s7, 0x70($sp)
	ld $s6, 0x60($sp)
	ld $s5, 0x50($sp)
	ld $s4, 0x40($sp)
	ld $s3, 0x30($sp)
	ld $s2, 0x20($sp)
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x90
