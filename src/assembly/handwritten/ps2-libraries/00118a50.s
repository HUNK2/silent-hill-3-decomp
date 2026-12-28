/* FUN_00118a50, 172 bytes.
   Kept as assembly: handwritten MMI image or MPEG kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_mc_luma_half_x
mpeg_mc_luma_half_x:
	pnor $t9, $zero, $zero
	psrlh $t9, $t9, 0xf
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $a3, 0x8($a0)
	lw $t6, 0x0($a0)
	lw $t5, 0x4($a0)
	addiu $t8, $zero, 0x1
	lw $t1, 0x10($a0)
	sll $t0, $t1, 0x1
	addiu $t3, $zero, -0x1
.L00118a7c:
	lq $t2, 0x0($a1)
	lq $t7, 0x0($a2)
	mtsab $t5, 0x0
	qfsrv $v0, $t7, $t2
	qfsrv $v1, $t2, $t7
	pextlb $t2, $zero, $v0
	addi $a3, $a3, -0x1
	pextub $t7, $zero, $v0
	mtsab $t8, 0x0
	qfsrv $v1, $v1, $v0
	pextlb $v0, $zero, $v1
	pextub $v1, $zero, $v1
	paddh $t2, $t2, $v0
	paddh $t7, $t7, $v1
	paddh $v0, $t2, $t9
	paddh $v1, $t7, $t9
	psrlh $v0, $v0, 0x1
	psrlh $v1, $v1, 0x1
	sq $v0, 0x0($t6)
	sq $v1, 0x10($t6)
	addu $a1, $a1, $t1
	addu $a2, $a2, $t1
	bgtz $a3, .L00118a7c
	 addu $t6, $t6, $t0
	addiu $a1, $a1, 0x80
	addiu $a2, $a2, 0x80
	lw $a3, 0xc($a0)
	and $t4, $t3, $a3
	bne $t4, $zero, .L00118a7c
	 daddu $t3, $zero, $zero
	jr $ra
	 nop
