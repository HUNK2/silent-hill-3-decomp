/* FUN_00113178, 436 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00113178
FUN_00113178:
	bne $a2, $zero, .L00113188
	 or $v1, $a0, $a1
.L00113180:
	jr $ra
	 daddu $v0, $zero, $zero
.L00113188:
	andi $v0, $v1, 0x7
	bne $v0, $zero, .L001132e4
	 daddu $v0, $a2, $zero
	andi $v0, $v1, 0xf
	sltiu $a3, $a2, 0x10
	lui $t1, 0x101
	ori $t1, $t1, 0x101
	dsll $t1, $t1, 0x10
	ori $t1, $t1, 0x101
	dsll $t1, $t1, 0x10
	ori $t1, $t1, 0x101
	or $v0, $v0, $a3
	bne $v0, $zero, .L00113260
	 daddu $a3, $a0, $zero
	lq $v1, 0x0($a0)
	pcpyld $t2, $t1, $t1
	lq $v0, 0x0($a1)
	lui $t0, 0x8080
	ori $t0, $t0, 0x8080
	dsll $t0, $t0, 0x10
	ori $t0, $t0, 0x8080
	dsll $t0, $t0, 0x10
	ori $t0, $t0, 0x8080
	psubw $v1, $v1, $v0
	pcpyld $t1, $t0, $t0
	pcpyud $v0, $v1, $a0
	daddu $t0, $a1, $zero
	or $v1, $v0, $v1
	bne $v1, $zero, .L001132e4
	 daddu $v0, $a2, $zero
	addiu $a2, $a2, -0x10
.L00113204:
	beq $a2, $zero, .L00113180
	 nop
	lq $v0, 0x0($a3)
	pnor $v1, $zero, $v0
	psubb $v0, $v0, $t2
	pand $v0, $v0, $v1
	pand $v1, $v0, $t1
	pcpyud $v0, $v1, $a0
	or $v0, $v0, $v1
	bne $v0, $zero, .L00113180
	 addiu $a3, $a3, 0x10
	sltiu $v0, $a2, 0x10
	lq $v1, 0x0($a3)
	bne $v0, $zero, .L001132d8
	 addiu $t0, $t0, 0x10
	lq $v0, 0x0($t0)
	psubw $v1, $v1, $v0
	pcpyud $v0, $v1, $a0
	or $v0, $v0, $v1
	beql $v0, $zero, .L00113204
	 addiu $a2, $a2, -0x10
	b .L001132dc
	 daddu $a0, $a3, $zero
.L00113260:
	sltiu $v0, $a2, 0x8
	bne $v0, $zero, .L001132d8
	 daddu $t0, $a1, $zero
	ld $v1, 0x0($a0)
	ld $v0, 0x0($a1)
	bne $v1, $v0, .L001132e4
	 daddu $v0, $a2, $zero
	addiu $a2, $a2, -0x8
	lui $t2, 0x8080
	ori $t2, $t2, 0x8080
	dsll $t2, $t2, 0x10
	ori $t2, $t2, 0x8080
	dsll $t2, $t2, 0x10
	ori $t2, $t2, 0x8080
.L00113298:
	beq $a2, $zero, .L00113180
	 nop
	ld $v0, 0x0($a3)
	nor $v1, $zero, $v0
	dsubu $v0, $v0, $t1
	and $v0, $v0, $v1
	and $v0, $v0, $t2
	bne $v0, $zero, .L00113180
	 addiu $a3, $a3, 0x8
	sltiu $v0, $a2, 0x8
	bne $v0, $zero, .L001132d8
	 addiu $t0, $t0, 0x8
	ld $v1, 0x0($a3)
	ld $v0, 0x0($t0)
	beql $v1, $v0, .L00113298
	 addiu $a2, $a2, -0x8
.L001132d8:
	daddu $a0, $a3, $zero
.L001132dc:
	daddu $a1, $t0, $zero
	daddu $v0, $a2, $zero
.L001132e4:
	beq $v0, $zero, .L00113320
	 addiu $a2, $a2, -0x1
	b .L00113314
	 lb $v1, 0x0($a0)
	nop
.L001132f8:
	beq $a2, $zero, .L00113180
	 nop
	beq $a3, $zero, .L00113180
	 addiu $a0, $a0, 0x1
	addiu $a1, $a1, 0x1
	lb $v1, 0x0($a0)
	addiu $a2, $a2, -0x1
.L00113314:
	lb $v0, 0x0($a1)
	beq $v1, $v0, .L001132f8
	 lbu $a3, 0x0($a0)
.L00113320:
	lbu $v0, 0x0($a1)
	lbu $v1, 0x0($a0)
	jr $ra
	 subu $v0, $v1, $v0
