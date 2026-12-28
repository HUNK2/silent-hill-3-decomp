/* FUN_00110418, 148 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00110418
FUN_00110418:
	sltiu $v0, $a2, 0x10
	bne $v0, $zero, .L00110464
	 or $v0, $a0, $a1
	andi $v0, $v0, 0xf
	bne $v0, $zero, .L00110464
	 nop
.L00110430:
	lq $v1, 0x0($a0)
	sltiu $a3, $a2, 0x20
	lq $v0, 0x0($a1)
	addiu $a0, $a0, 0x10
	pxor $t0, $v0, $v1
	addiu $v0, $a1, 0x10
	pcpyud $t2, $t0, $a3
	or $t1, $t2, $t0
	movz $a1, $v0, $t1
	bnel $t1, $zero, .L00110464
	 addiu $a0, $a0, -0x10
	beq $a3, $zero, .L00110430
	 addiu $a2, $a2, -0x10
.L00110464:
	lui $v0, 0xffff
	addiu $a2, $a2, -0x1
	ori $v0, $v0, 0xffff
	beq $a2, $v0, .L001104a4
	 nop
	lui $a3, 0xffff
	ori $a3, $a3, 0xffff
.L00110480:
	lbu $v1, 0x0($a0)
	lbu $v0, 0x0($a1)
	beq $v1, $v0, .L00110498
	 addiu $a0, $a0, 0x1
	jr $ra
	 subu $v0, $v1, $v0
.L00110498:
	addiu $a2, $a2, -0x1
	bne $a2, $a3, .L00110480
	 addiu $a1, $a1, 0x1
.L001104a4:
	jr $ra
	 daddu $v0, $zero, $zero
