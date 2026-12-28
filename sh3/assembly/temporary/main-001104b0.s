/* FUN_001104b0, 176 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_001104b0
FUN_001104b0:
	daddu $t0, $a0, $zero
	sltiu $v0, $a2, 0x20
	bne $v0, $zero, .L0011052c
	 daddu $v1, $t0, $zero
	or $v0, $a1, $t0
	andi $v0, $v0, 0xf
	bnel $v0, $zero, .L00110530
	 addiu $a2, $a2, -0x1
	daddu $a3, $t0, $zero
.L001104d4:
	lq $v1, 0x0($a1)
	addiu $a2, $a2, -0x20
	addiu $a1, $a1, 0x10
	sltiu $a0, $a2, 0x20
	sq $v1, 0x0($a3)
	addiu $a3, $a3, 0x10
	lq $v0, 0x0($a1)
	addiu $a1, $a1, 0x10
	sq $v0, 0x0($a3)
	beq $a0, $zero, .L001104d4
	 addiu $a3, $a3, 0x10
	sltiu $v0, $a2, 0x8
	bne $v0, $zero, .L0011052c
	 daddu $v1, $a3, $zero
.L0011050c:
	ld $v1, 0x0($a1)
	addiu $a2, $a2, -0x8
	addiu $a1, $a1, 0x8
	sltiu $v0, $a2, 0x8
	sd $v1, 0x0($a3)
	beq $v0, $zero, .L0011050c
	 addiu $a3, $a3, 0x8
	daddu $v1, $a3, $zero
.L0011052c:
	addiu $a2, $a2, -0x1
.L00110530:
	addiu $v0, $zero, -0x1
	beq $a2, $v0, .L00110558
	 daddu $a0, $v0, $zero
.L0011053c:
	lbu $v0, 0x0($a1)
	addiu $a2, $a2, -0x1
	addiu $a1, $a1, 0x1
	sb $v0, 0x0($v1)
	addiu $v1, $v1, 0x1
	bne $a2, $a0, .L0011053c
	 nop
.L00110558:
	jr $ra
	 daddu $v0, $t0, $zero
