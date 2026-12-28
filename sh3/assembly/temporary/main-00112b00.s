/* FUN_00112b00, 300 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00112b00
FUN_00112b00:
	addiu $sp, $sp, -0x20
	sq $s0, 0x0($sp)
	daddu $s0, $a0, $zero
	andi $v0, $s0, 0x7
	bne $v0, $zero, .L00112bf4
	 sq $ra, 0x10($sp)
	andi $v0, $s0, 0xf
	lui $v1, 0x101
	ori $v1, $v1, 0x101
	dsll $v1, $v1, 0x10
	ori $v1, $v1, 0x101
	dsll $v1, $v1, 0x10
	ori $v1, $v1, 0x101
	lui $a0, 0x8080
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0x8080
	bne $v0, $zero, .L00112bb0
	 ld $a2, 0x0($s0)
	lq $v0, 0x0($s0)
	pcpyld $a3, $v1, $v1
	pcpyld $t0, $a0, $a0
	psubb $v1, $v0, $a3
	pnor $v0, $zero, $v0
	pand $v1, $v1, $v0
	pand $v1, $v1, $t0
	pcpyud $v0, $v1, $v1
	or $v1, $v0, $v1
	bne $v1, $zero, .L00112bf4
	 daddu $a0, $s0, $zero
	addiu $a2, $a0, 0x10
.L00112b84:
	lq $v0, 0x0($a2)
	pnor $v1, $zero, $v0
	psubb $v0, $v0, $a3
	pand $v0, $v0, $v1
	pand $v0, $v0, $t0
	pcpyud $v1, $v0, $v0
	or $v0, $v0, $v1
	beql $v0, $zero, .L00112b84
	 addiu $a2, $a2, 0x10
	b .L00112bf4
	 daddu $a0, $a2, $zero
.L00112bb0:
	daddu $a3, $v1, $zero
	daddu $t0, $a0, $zero
	dsubu $v1, $a2, $v1
	nor $v0, $zero, $a2
	and $v1, $v1, $v0
	and $v1, $v1, $a0
	bne $v1, $zero, .L00112bf4
	 daddu $a0, $s0, $zero
	addiu $a2, $s0, 0x8
.L00112bd4:
	ld $v0, 0x0($a2)
	nor $v1, $zero, $v0
	dsubu $v0, $v0, $a3
	and $v0, $v0, $v1
	and $v0, $v0, $t0
	beql $v0, $zero, .L00112bd4
	 addiu $a2, $a2, 0x8
	daddu $a0, $a2, $zero
.L00112bf4:
	lb $v0, 0x0($a0)
	nop
	nop
	nop
	nop
	bnel $v0, $zero, .L00112bf4
	 addiu $a0, $a0, 0x1
	jal FUN_00112d78
	 nop
	daddu $v0, $s0, $zero
	lq $ra, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x20
