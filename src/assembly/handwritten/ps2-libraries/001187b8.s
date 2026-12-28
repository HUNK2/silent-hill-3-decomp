/* FUN_001187b8, 116 bytes.
   Kept as assembly: handwritten MMI image or MPEG kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_mc_luma_copy
mpeg_mc_luma_copy:
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $a3, 0x8($a0)
	lw $t6, 0x0($a0)
	lw $t5, 0x4($a0)
	lw $t4, 0x10($a0)
	sll $t3, $t4, 0x1
	addiu $t7, $zero, -0x1
	mtsab $t5, 0x0
.L001187dc:
	lq $t0, 0x0($a1)
	addi $a3, $a3, -0x1
	lq $t1, 0x0($a2)
	addu $a1, $a1, $t4
	qfsrv $t2, $t1, $t0
	pextlb $t0, $zero, $t2
	pextub $t1, $zero, $t2
	sq $t0, 0x0($t6)
	addu $a2, $a2, $t4
	sq $t1, 0x10($t6)
	bgtz $a3, .L001187dc
	 addu $t6, $t6, $t3
	addiu $a1, $a1, 0x80
	addiu $a2, $a2, 0x80
	lw $a3, 0xc($a0)
	and $t2, $t7, $a3
	bne $t2, $zero, .L001187dc
	 daddu $t7, $zero, $zero
	jr $ra
	 nop
