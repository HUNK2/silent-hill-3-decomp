/* FUN_0019b240, 196 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_0019b240
FUN_0019b240:
	beq $a1, $zero, .L0019b2fc
	 andi $t6, $a0, 0xf
	beq $t6, $zero, .L0019b280
	 addi $t7, $zero, 0x10
	sub $t6, $t7, $t6
	slt $t7, $a1, $t6
	bnel $t7, $zero, .L0019b2e0
	 add $t6, $a1, $zero
	sub $a1, $a1, $t6
.L0019b264:
	sb $zero, 0x0($a0)
	addi $t6, $t6, -0x1
	addiu $a0, $a0, 0x1
	nop
	nop
	bne $t6, $zero, .L0019b264
	 nop
.L0019b280:
	srl $t6, $a1, 0x6
	beq $t6, $zero, .L0019b2a8
	 nop
.L0019b28c:
	addiu $t6, $t6, -0x1
	sq $zero, 0x0($a0)
	sq $zero, 0x10($a0)
	sq $zero, 0x20($a0)
	sq $zero, 0x30($a0)
	bne $t6, $zero, .L0019b28c
	 addiu $a0, $a0, 0x40
.L0019b2a8:
	andi $t6, $a1, 0x3f
	srl $t6, $t6, 0x4
	beq $t6, $zero, .L0019b2d4
	 nop
.L0019b2b8:
	sq $zero, 0x0($a0)
	addiu $t6, $t6, -0x1
	addiu $a0, $a0, 0x10
	nop
	nop
	bne $t6, $zero, .L0019b2b8
	 nop
.L0019b2d4:
	andi $t6, $a1, 0xf
	beq $t6, $zero, .L0019b2fc
	 nop
.L0019b2e0:
	sb $zero, 0x0($a0)
	addiu $t6, $t6, -0x1
	addiu $a0, $a0, 0x1
	nop
	nop
	bne $t6, $zero, .L0019b2e0
	 nop
.L0019b2fc:
	jr $ra
	 nop
