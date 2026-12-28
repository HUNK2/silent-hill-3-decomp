/* FUN_00112fc8, 428 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00112fc8
FUN_00112fc8:
	daddu $t0, $a0, $zero
	andi $v0, $t0, 0x7
	bnel $v0, $zero, .L001130e4
	 lb $v0, 0x0($a0)
	andi $v1, $t0, 0xf
	bnel $v1, $zero, .L00113074
	 ld $v0, 0x0($t0)
	lui $a3, 0x101
	ori $a3, $a3, 0x101
	dsll $a3, $a3, 0x10
	ori $a3, $a3, 0x101
	dsll $a3, $a3, 0x10
	ori $a3, $a3, 0x101
	lq $v0, 0x0($t0)
	pcpyld $t1, $a3, $a3
	lui $a0, 0x8080
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	psubb $v1, $v0, $t1
	pnor $v0, $zero, $v0
	pcpyld $t2, $a0, $a0
	pand $v1, $v1, $v0
	pand $v1, $v1, $t2
	pcpyud $v0, $v1, $a0
	or $v1, $v1, $v0
	bne $v1, $zero, .L001130dc
	 daddu $a3, $t0, $zero
	addiu $a3, $a3, 0x10
	nop
.L00113048:
	lq $v0, 0x0($a3)
	pnor $v1, $zero, $v0
	psubb $v0, $v0, $t1
	pand $v0, $v0, $v1
	pand $v0, $v0, $t2
	pcpyud $v1, $v0, $a0
	or $v0, $v0, $v1
	beq $v0, $zero, .L00113048
	 addiu $a3, $a3, 0x10
	b .L001130dc
	 addiu $a3, $a3, -0x10
.L00113074:
	lui $t1, 0x101
	ori $t1, $t1, 0x101
	dsll $t1, $t1, 0x10
	ori $t1, $t1, 0x101
	dsll $t1, $t1, 0x10
	ori $t1, $t1, 0x101
	lui $a0, 0x8080
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	dsubu $v1, $v0, $t1
	nor $v0, $zero, $v0
	and $v1, $v1, $v0
	and $v1, $v1, $a0
	bne $v1, $zero, .L001130dc
	 daddu $a3, $t0, $zero
	addiu $a3, $a3, 0x8
.L001130c0:
	ld $v0, 0x0($a3)
	nor $v1, $zero, $v0
	dsubu $v0, $v0, $t1
	and $v0, $v0, $v1
	and $v0, $v0, $a0
	beql $v0, $zero, .L001130c0
	 addiu $a3, $a3, 0x8
.L001130dc:
	daddu $a0, $a3, $zero
	lb $v0, 0x0($a0)
.L001130e4:
	beq $v0, $zero, .L0011310c
	 addiu $a2, $a2, -0x1
	addiu $a0, $a0, 0x1
.L001130f0:
	lb $v0, 0x0($a0)
	nop
	nop
	nop
	nop
	bnel $v0, $zero, .L001130f0
	 addiu $a0, $a0, 0x1
.L0011310c:
	lui $v0, 0xffff
	ori $v0, $v0, 0xffff
	beq $a2, $v0, .L0011316c
	 nop
	lbu $v0, 0x0($a1)
	addiu $a1, $a1, 0x1
	sb $v0, 0x0($a0)
	sll $v0, $v0, 0x18
	beq $v0, $zero, .L0011316c
	 addiu $a0, $a0, 0x1
	lui $v1, 0xffff
	ori $v1, $v1, 0xffff
	nop
.L00113140:
	beql $a2, $zero, .L00113148
	 sb $zero, 0x0($a0)
.L00113148:
	addiu $a2, $a2, -0x1
	beq $a2, $v1, .L0011316c
	 nop
	lbu $v0, 0x0($a1)
	addiu $a1, $a1, 0x1
	sb $v0, 0x0($a0)
	sll $v0, $v0, 0x18
	bne $v0, $zero, .L00113140
	 addiu $a0, $a0, 0x1
.L0011316c:
	jr $ra
	 daddu $v0, $t0, $zero
