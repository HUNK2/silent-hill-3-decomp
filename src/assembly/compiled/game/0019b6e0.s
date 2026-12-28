/* FUN_0019b6e0, 196 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl dma_channel_set_interrupt
dma_channel_set_interrupt:
	lui $v1, 0x1000
	lui $a2, %hi(D_003bf2a0)
	ori $v1, $v1, 0xe010
	sll $a3, $a0, 0x2
	lw $t0, 0x0($v1)
	addiu $a2, $a2, %lo(D_003bf2a0)
	addiu $sp, $sp, -0x10
	addu $t1, $a2, $a3
	lui $v1, %hi(D_003bf2d0)
	sw $t0, 0xc($sp)
	addiu $v1, $v1, %lo(D_003bf2d0)
	lw $t0, 0x0($t1)
	addu $a3, $v1, $a3
	lw $a2, 0x0($a3)
	lw $v1, 0xc($sp)
	or $a2, $t0, $a2
	and $v1, $v1, $a2
	sw $v1, 0xc($sp)
	lw $a2, 0x0($t1)
	lw $v1, 0xc($sp)
	or $v1, $v1, $a2
	sw $v1, 0xc($sp)
	lw $a2, 0x0($a3)
	lw $v1, 0xc($sp)
	and $v1, $v1, $a2
	beq $v1, $zero, .L0019b750
	 addiu $t2, $zero, 0x1
	daddu $t2, $zero, $zero
.L0019b750:
	beq $a1, $zero, .L0019b760
	 nop
	beq $t2, $zero, .L0019b770
	 nop
.L0019b760:
	bne $a1, $zero, .L0019b79c
	 nop
	beq $t2, $zero, .L0019b79c
	 nop
.L0019b770:
	lui $v1, %hi(D_003bf2d0)
	sll $a0, $a0, 0x2
	addiu $v1, $v1, %lo(D_003bf2d0)
	lui $at, 0x1001
	addu $v1, $v1, $a0
	lw $a0, 0x0($v1)
	lw $v1, 0xc($sp)
	or $v1, $v1, $a0
	sw $v1, 0xc($sp)
	lw $v1, 0xc($sp)
	sw $v1, -0x1ff0($at)
.L0019b79c:
	jr $ra
	 addiu $sp, $sp, 0x10
