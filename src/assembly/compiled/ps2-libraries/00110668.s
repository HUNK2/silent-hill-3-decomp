/* FUN_00110668, 192 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00110668
FUN_00110668:
	sltiu $v0, $a2, 0x8
	bne $v0, $zero, .L001106e8
	 daddu $v1, $a0, $zero
	andi $v0, $a0, 0xf
	bne $v0, $zero, .L001106e8
	 daddu $a3, $a0, $zero
	andi $t1, $a1, 0xff
	sltiu $t2, $a2, 0x20
	daddu $t0, $t1, $zero
	dsll $v1, $t0, 0x8
	or $t0, $v1, $t1
	pcpyh $v1, $t0
	bne $t2, $zero, .L001106d4
	 sltiu $v0, $a2, 0x8
	pcpyld $t0, $v1, $v1
.L001106a4:
	sq $t0, 0x0($a3)
	addiu $a2, $a2, -0x20
	addiu $a3, $a3, 0x10
	sltiu $v0, $a2, 0x20
	sq $t0, 0x0($a3)
	beq $v0, $zero, .L001106a4
	 addiu $a3, $a3, 0x10
	b .L001106d4
	 sltiu $v0, $a2, 0x8
.L001106c8:
	addiu $a2, $a2, -0x8
	addiu $a3, $a3, 0x8
	sltiu $v0, $a2, 0x8
.L001106d4:
	nop
	nop
	beql $v0, $zero, .L001106c8
	 sd $v1, 0x0($a3)
	daddu $v1, $a3, $zero
.L001106e8:
	lui $v0, 0xffff
	addiu $a2, $a2, -0x1
	ori $v0, $v0, 0xffff
	beq $a2, $v0, .L00110720
	 nop
	lui $v0, 0xffff
	ori $v0, $v0, 0xffff
.L00110704:
	sb $a1, 0x0($v1)
	addiu $a2, $a2, -0x1
	addiu $v1, $v1, 0x1
	nop
	nop
	bne $a2, $v0, .L00110704
	 nop
.L00110720:
	jr $ra
	 daddu $v0, $a0, $zero
