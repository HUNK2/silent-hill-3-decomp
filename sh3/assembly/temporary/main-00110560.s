/* FUN_00110560, 260 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00110560
FUN_00110560:
	daddu $t0, $a0, $zero
	sltu $v0, $a1, $t0
	beq $v0, $zero, .L001105b8
	 daddu $v1, $t0, $zero
	addu $a3, $a1, $a2
	sltu $v0, $t0, $a3
	beq $v0, $zero, .L001105b8
	 addiu $v0, $zero, -0x1
	addu $v1, $t0, $a2
	addiu $a2, $a2, -0x1
	beq $a2, $v0, .L0011065c
	 daddu $a1, $a3, $zero
	daddu $a0, $v0, $zero
.L00110594:
	addiu $a1, $a1, -0x1
	addiu $v1, $v1, -0x1
	lbu $v0, 0x0($a1)
	addiu $a2, $a2, -0x1
	sb $v0, 0x0($v1)
	bne $a2, $a0, .L00110594
	 nop
	jr $ra
	 daddu $v0, $t0, $zero
.L001105b8:
	sltiu $v0, $a2, 0x20
	bnel $v0, $zero, .L00110634
	 addiu $a2, $a2, -0x1
	or $v0, $a1, $v1
	andi $v0, $v0, 0xf
	bnel $v0, $zero, .L00110634
	 addiu $a2, $a2, -0x1
	daddu $a3, $v1, $zero
.L001105d8:
	lq $v1, 0x0($a1)
	addiu $a2, $a2, -0x20
	addiu $a1, $a1, 0x10
	sltiu $a0, $a2, 0x20
	sq $v1, 0x0($a3)
	addiu $a3, $a3, 0x10
	lq $v0, 0x0($a1)
	addiu $a1, $a1, 0x10
	sq $v0, 0x0($a3)
	beq $a0, $zero, .L001105d8
	 addiu $a3, $a3, 0x10
	sltiu $v0, $a2, 0x8
	bne $v0, $zero, .L00110630
	 daddu $v1, $a3, $zero
.L00110610:
	ld $v1, 0x0($a1)
	addiu $a2, $a2, -0x8
	addiu $a1, $a1, 0x8
	sltiu $v0, $a2, 0x8
	sd $v1, 0x0($a3)
	beq $v0, $zero, .L00110610
	 addiu $a3, $a3, 0x8
	daddu $v1, $a3, $zero
.L00110630:
	addiu $a2, $a2, -0x1
.L00110634:
	addiu $v0, $zero, -0x1
	beq $a2, $v0, .L0011065c
	 daddu $a0, $v0, $zero
.L00110640:
	lbu $v0, 0x0($a1)
	addiu $a2, $a2, -0x1
	addiu $a1, $a1, 0x1
	sb $v0, 0x0($v1)
	addiu $v1, $v1, 0x1
	bne $a2, $a0, .L00110640
	 nop
.L0011065c:
	jr $ra
	 daddu $v0, $t0, $zero
