/* FUN_00112c30, 324 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00112c30
FUN_00112c30:
	or $t0, $a0, $a1
	andi $v0, $t0, 0x7
	bnel $v0, $zero, .L00112d60
	 lb $v0, 0x0($a0)
	andi $t1, $t0, 0xf
	lui $a3, 0x101
	ori $a3, $a3, 0x101
	dsll $a3, $a3, 0x10
	ori $a3, $a3, 0x101
	dsll $a3, $a3, 0x10
	ori $a3, $a3, 0x101
	lui $a2, 0x8080
	ori $a2, $a2, 0x8080
	dsll $a2, $a2, 0x10
	ori $a2, $a2, 0x8080
	dsll $a2, $a2, 0x10
	ori $a2, $a2, 0x8080
	bne $t1, $zero, .L00112cf4
	 ld $v0, 0x0($a1)
	lq $v1, 0x0($a0)
	pcpyld $t0, $a3, $a3
	lq $v0, 0x0($a1)
	pcpyld $t2, $a2, $a2
	psubw $a3, $v0, $v1
	pcpyud $a2, $a3, $a0
	or $v1, $a2, $a3
	bnel $v1, $zero, .L00112d60
	 lb $v0, 0x0($a0)
	lq $v0, 0x0($a0)
	pnor $v1, $zero, $v0
.L00112ca8:
	psubb $v0, $v0, $t0
	pand $v0, $v0, $v1
	pand $v0, $v0, $t2
	pcpyud $v1, $v0, $a0
	or $a2, $v1, $v0
	beq $a2, $zero, .L00112ccc
	 addiu $a0, $a0, 0x10
	jr $ra
	 daddu $v0, $zero, $zero
.L00112ccc:
	addiu $a1, $a1, 0x10
	lq $v0, 0x0($a0)
	lq $v1, 0x0($a1)
	psubw $a3, $v0, $v1
	pcpyud $a2, $a3, $a0
	or $t1, $a2, $a3
	beql $t1, $zero, .L00112ca8
	 pnor $v1, $zero, $v0
	b .L00112d60
	 lb $v0, 0x0($a0)
.L00112cf4:
	ld $v1, 0x0($a0)
	bnel $v1, $v0, .L00112d60
	 lb $v0, 0x0($a0)
	ld $v0, 0x0($a0)
	nor $t0, $zero, $v0
.L00112d08:
	dsubu $v0, $v0, $a3
	and $v0, $v0, $t0
	and $v0, $v0, $a2
	beq $v0, $zero, .L00112d24
	 addiu $a0, $a0, 0x8
	jr $ra
	 daddu $v0, $zero, $zero
.L00112d24:
	addiu $a1, $a1, 0x8
	ld $v0, 0x0($a0)
	ld $v1, 0x0($a1)
	beql $v1, $v0, .L00112d08
	 nor $t0, $zero, $v0
	b .L00112d60
	 lb $v0, 0x0($a0)
.L00112d40:
	sll $v0, $v1, 0x18
	lb $v1, 0x0($a1)
	sra $v0, $v0, 0x18
	bnel $v0, $v1, .L00112d68
	 lbu $v1, 0x0($a0)
	addiu $a0, $a0, 0x1
	addiu $a1, $a1, 0x1
	lb $v0, 0x0($a0)
.L00112d60:
	bne $v0, $zero, .L00112d40
	 lbu $v1, 0x0($a0)
.L00112d68:
	lbu $v0, 0x0($a1)
	jr $ra
	 subu $v0, $v1, $v0
