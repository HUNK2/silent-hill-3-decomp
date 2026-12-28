/* FUN_00110338, 224 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00110338
FUN_00110338:
	sltiu $v0, $a2, 0x10
	bne $v0, $zero, .L001103d8
	 andi $a1, $a1, 0xff
	andi $v0, $a0, 0xf
	bne $v0, $zero, .L001103d8
	 daddu $a3, $a0, $zero
	dsll $v1, $a1, 0x8
	lui $v0, 0x101
	ori $v0, $v0, 0x101
	dsll $v0, $v0, 0x10
	ori $v0, $v0, 0x101
	dsll $v0, $v0, 0x10
	ori $v0, $v0, 0x101
	daddu $t2, $v1, $a1
	lui $v1, 0x8080
	ori $v1, $v1, 0x8080
	dsll $v1, $v1, 0x10
	ori $v1, $v1, 0x8080
	dsll $v1, $v1, 0x10
	ori $v1, $v1, 0x8080
	pcpyh $t0, $t2
	pcpyld $t1, $t0, $t0
	daddu $a0, $v0, $zero
	pcpyld $t0, $v1, $v1
.L00110398:
	lq $v0, 0x0($a3)
	pxor $v0, $v0, $t1
	pcpyld $t2, $a0, $a0
	pnor $v1, $zero, $v0
	psubb $v0, $v0, $t2
	pand $v0, $v0, $v1
	pand $v0, $v0, $t0
	pcpyud $v1, $v0, $t1
	or $v0, $v0, $v1
	bnel $v0, $zero, .L001103d8
	 daddu $a0, $a3, $zero
	addiu $a2, $a2, -0x10
	sltiu $v0, $a2, 0x10
	beq $v0, $zero, .L00110398
	 addiu $a3, $a3, 0x10
	daddu $a0, $a3, $zero
.L001103d8:
	lui $v0, 0xffff
	addiu $a2, $a2, -0x1
	ori $v0, $v0, 0xffff
	beq $a2, $v0, .L00110408
	 nop
	lui $v1, 0xffff
	ori $v1, $v1, 0xffff
.L001103f4:
	lbu $v0, 0x0($a0)
	beq $v0, $a1, .L00110410
	 addiu $a2, $a2, -0x1
	bne $a2, $v1, .L001103f4
	 addiu $a0, $a0, 0x1
.L00110408:
	jr $ra
	 daddu $v0, $zero, $zero
.L00110410:
	jr $ra
	 daddu $v0, $a0, $zero
