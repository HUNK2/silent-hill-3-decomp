/* FUN_0019b310, 184 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl memory_fill_words
memory_fill_words:
	beq $a2, $zero, .L0019b3c0
	 pextlw $a1, $a1, $a1
	andi $t6, $a0, 0x3
	pextlw $a1, $a1, $a1
	beq $t6, $zero, .L0019b358
	 addi $t7, $zero, 0x4
	sub $t6, $t7, $t6
	slt $t7, $a2, $t6
	bnel $t7, $zero, .L0019b3a4
	 add $t6, $a2, $zero
	sub $a2, $a2, $t6
.L0019b33c:
	sw $a1, 0x0($a0)
	addi $t6, $t6, -0x1
	addiu $a0, $a0, 0x4
	nop
	nop
	bne $t6, $zero, .L0019b33c
	 nop
.L0019b358:
	srl $t7, $a0, 0x18
	addi $t7, $t7, -0x7
	beq $t7, $zero, .L0019b370
	 slti $t6, $a2, 0x9b0
	lui $t7, 0x2000
	movn $t7, $zero, $t6
.L0019b370:
	srl $t6, $a2, 0x4
	beq $t6, $zero, .L0019b398
	 addu $a0, $a0, $t7
.L0019b37c:
	addiu $t6, $t6, -0x1
	sq $a1, 0x0($a0)
	sq $a1, 0x10($a0)
	sq $a1, 0x20($a0)
	sq $a1, 0x30($a0)
	bne $t6, $zero, .L0019b37c
	 addiu $a0, $a0, 0x40
.L0019b398:
	andi $t6, $a2, 0xf
	beq $t6, $zero, .L0019b3c0
	 nop
.L0019b3a4:
	sw $a1, 0x0($a0)
	addiu $t6, $t6, -0x1
	addiu $a0, $a0, 0x4
	nop
	nop
	bne $t6, $zero, .L0019b3a4
	 nop
.L0019b3c0:
	jr $ra
	 nop
