/* FUN_00113330, 444 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00113330
FUN_00113330:
	daddu $t0, $a0, $zero
	or $a3, $a1, $a0
	addiu $t2, $zero, 0x10
	andi $v0, $a3, 0x7
	addiu $t1, $zero, 0x8
	bne $v0, $zero, .L00113498
	 andi $v0, $a3, 0xf
	movz $t1, $t2, $v0
	bne $v0, $zero, .L00113404
	 sltu $v0, $a2, $t1
	bne $v0, $zero, .L00113498
	 nop
	lui $a3, 0x101
	ori $a3, $a3, 0x101
	dsll $a3, $a3, 0x10
	ori $a3, $a3, 0x101
	dsll $a3, $a3, 0x10
	ori $a3, $a3, 0x101
	lq $v1, 0x0($a1)
	pcpyld $t1, $a3, $a3
	pnor $v1, $zero, $v1
	lui $a3, 0x8080
	ori $a3, $a3, 0x8080
	dsll $a3, $a3, 0x10
	ori $a3, $a3, 0x8080
	dsll $a3, $a3, 0x10
	ori $a3, $a3, 0x8080
	psubb $v0, $v1, $t1
	pcpyld $t2, $a3, $a3
	pand $v0, $v0, $v1
	pand $v0, $v0, $t2
	pcpyud $v1, $v0, $a0
	or $v1, $v0, $v1
	bne $v1, $zero, .L00113494
	 daddu $a3, $t0, $zero
	lq $v1, 0x0($a1)
	addiu $a2, $a2, -0x10
	addiu $a1, $a1, 0x10
	sltiu $v0, $a2, 0x10
	sq $v1, 0x0($a3)
	bne $v0, $zero, .L00113494
	 addiu $a3, $a3, 0x10
	lq $v0, 0x0($a1)
	pnor $v1, $zero, $v0
	psubb $v0, $v0, $t1
	pand $v0, $v0, $v1
	pand $v0, $v0, $t2
	pcpyud $v1, $v0, $a0
	or $v0, $v0, $v1
	beql $v0, $zero, .L00113460
	 lq $v1, 0x0($a1)
	b .L00113498
	 daddu $a0, $a3, $zero
.L00113404:
	bne $v0, $zero, .L00113498
	 nop
	ld $v1, 0x0($a1)
	lui $t1, 0x101
	ori $t1, $t1, 0x101
	dsll $t1, $t1, 0x10
	ori $t1, $t1, 0x101
	dsll $t1, $t1, 0x10
	ori $t1, $t1, 0x101
	lui $t2, 0x8080
	ori $t2, $t2, 0x8080
	dsll $t2, $t2, 0x10
	ori $t2, $t2, 0x8080
	dsll $t2, $t2, 0x10
	ori $t2, $t2, 0x8080
	dsubu $v0, $v1, $t1
	nor $v1, $zero, $v1
	and $v0, $v0, $v1
	and $v0, $v0, $t2
	bne $v0, $zero, .L00113494
	 daddu $a3, $t0, $zero
	ld $v1, 0x0($a1)
	nop
.L00113460:
	addiu $a2, $a2, -0x8
	addiu $a1, $a1, 0x8
	sltiu $v0, $a2, 0x8
	sd $v1, 0x0($a3)
	bne $v0, $zero, .L00113494
	 addiu $a3, $a3, 0x8
	ld $v0, 0x0($a1)
	nor $v1, $zero, $v0
	dsubu $v0, $v0, $t1
	and $v0, $v0, $v1
	and $v0, $v0, $t2
	beql $v0, $zero, .L00113460
	 ld $v1, 0x0($a1)
.L00113494:
	daddu $a0, $a3, $zero
.L00113498:
	beq $a2, $zero, .L001134e4
	 daddu $v0, $a2, $zero
	lbu $v0, 0x0($a1)
	addiu $a2, $a2, -0x1
	addiu $a1, $a1, 0x1
	sb $v0, 0x0($a0)
	sll $v0, $v0, 0x18
	bne $v0, $zero, .L00113498
	 addiu $a0, $a0, 0x1
	daddu $v0, $a2, $zero
	beq $v0, $zero, .L001134e4
	 addiu $a2, $a2, -0x1
.L001134c8:
	sb $zero, 0x0($a0)
	daddu $v0, $a2, $zero
	addiu $a0, $a0, 0x1
	addiu $a2, $a2, -0x1
	nop
	bne $v0, $zero, .L001134c8
	 nop
.L001134e4:
	jr $ra
	 daddu $v0, $t0, $zero
