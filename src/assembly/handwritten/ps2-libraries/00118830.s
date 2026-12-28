/* FUN_00118830, 148 bytes.
   Kept as assembly: handwritten MMI image or MPEG kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_mc_chroma_copy
mpeg_mc_chroma_copy:
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $t6, 0x0($a0)
	lw $t5, 0x4($a0)
	lw $t4, 0x10($a0)
	sll $t3, $t4, 0x1
	mtsab $t5, 0x0
	addiu $t8, $zero, -0x1
.L00118850:
	lw $a3, 0x8($a0)
	addiu $t7, $zero, -0x1
.L00118858:
	ld $t0, 0x0($a1)
	ld $t1, 0x0($a2)
	pcpyld $t0, $t1, $t0
	qfsrv $t1, $t0, $t0
	pextlb $t0, $zero, $t1
	sq $t0, 0x0($t6)
	addi $a3, $a3, -0x1
	addu $a1, $a1, $t4
	addu $t6, $t6, $t3
	bgtz $a3, .L00118858
	 addu $a2, $a2, $t4
	addiu $a1, $a1, 0x140
	addiu $a2, $a2, 0x140
	lw $a3, 0xc($a0)
	and $t2, $t7, $a3
	bne $t2, $zero, .L00118858
	 daddu $t7, $zero, $zero
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $t6, 0x0($a0)
	addiu $a1, $a1, 0x40
	addiu $a2, $a2, 0x40
	addiu $t6, $t6, 0x80
	bne $t8, $zero, .L00118850
	 daddu $t8, $zero, $zero
	jr $ra
	 nop
