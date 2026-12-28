/* FUN_00112e90, 312 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00112e90
FUN_00112e90:
	andi $v0, $a0, 0x7
	bne $v0, $zero, .L00112fa4
	 daddu $a3, $a0, $zero
	andi $v1, $a0, 0xf
	lui $v0, 0x101
	ori $v0, $v0, 0x101
	dsll $v0, $v0, 0x10
	ori $v0, $v0, 0x101
	dsll $v0, $v0, 0x10
	ori $v0, $v0, 0x101
	bne $v1, $zero, .L00112f34
	 daddu $a1, $a0, $zero
	lq $v1, 0x0($a1)
	pcpyld $t0, $v0, $v0
	lui $a0, 0x8080
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	psubb $v0, $v1, $t0
	pnor $v1, $zero, $v1
	pcpyld $t1, $a0, $a0
	pand $v0, $v0, $v1
	pand $v0, $v0, $t1
	pcpyud $v1, $v0, $t0
	or $a2, $v1, $v0
	bnel $a2, $zero, .L00112fa4
	 daddu $a0, $a1, $zero
	addiu $a1, $a1, 0x10
.L00112f08:
	lq $v0, 0x0($a1)
	pnor $v1, $zero, $v0
	psubb $v0, $v0, $t0
	pand $v0, $v0, $v1
	pand $a0, $v0, $t1
	pcpyud $v1, $a0, $a2
	or $v1, $v1, $a0
	beql $v1, $zero, .L00112f08
	 addiu $a1, $a1, 0x10
	b .L00112fa4
	 daddu $a0, $a1, $zero
.L00112f34:
	ld $v1, 0x0($a1)
	lui $a0, 0x8080
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	dsubu $v0, $v1, $v0
	nor $v1, $zero, $v1
	and $v0, $v0, $v1
	and $v0, $v0, $a0
	bnel $v0, $zero, .L00112fa4
	 daddu $a0, $a1, $zero
	lui $a2, 0x101
	ori $a2, $a2, 0x101
	dsll $a2, $a2, 0x10
	ori $a2, $a2, 0x101
	dsll $a2, $a2, 0x10
	ori $a2, $a2, 0x101
	addiu $a1, $a1, 0x8
.L00112f84:
	ld $v0, 0x0($a1)
	nor $v1, $zero, $v0
	dsubu $v0, $v0, $a2
	and $v0, $v0, $v1
	and $v0, $v0, $a0
	beql $v0, $zero, .L00112f84
	 addiu $a1, $a1, 0x8
	daddu $a0, $a1, $zero
.L00112fa4:
	lb $v0, 0x0($a0)
	nop
	nop
	nop
	nop
	bnel $v0, $zero, .L00112fa4
	 addiu $a0, $a0, 0x1
	jr $ra
	 subu $v0, $a0, $a3
