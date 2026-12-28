/* FUN_00119270, 288 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_mc_luma_avg_half_xy
mpeg_mc_luma_avg_half_xy:
	pnor $t9, $zero, $zero
	psrlh $t9, $t9, 0xf
	psllh $t9, $t9, 0x1
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $a3, 0x8($a0)
	lw $t6, 0x0($a0)
	lw $t5, 0x4($a0)
	lw $t8, 0x10($a0)
	addiu $t4, $zero, 0x1
	lq $t0, 0x0($a1)
	lq $t1, 0x0($a2)
	mtsab $t5, 0x0
	qfsrv $t2, $t1, $t0
	qfsrv $t7, $t0, $t1
	pextlb $t0, $zero, $t2
	pextub $t1, $zero, $t2
	addiu $t3, $zero, -0x1
	mtsab $t4, 0x0
	qfsrv $t7, $t7, $t2
	pextlb $t2, $zero, $t7
	pextub $t7, $zero, $t7
	paddh $t0, $t0, $t2
	beq $a3, $zero, .L00119370
	 paddh $t1, $t1, $t7
.L001192d4:
	addu $a1, $a1, $t8
	addu $a2, $a2, $t8
	lq $t2, 0x0($a1)
	lq $t7, 0x0($a2)
	mtsab $t5, 0x0
	qfsrv $v0, $t7, $t2
	qfsrv $v1, $t2, $t7
	pextlb $t2, $zero, $v0
	addi $a3, $a3, -0x1
	pextub $t7, $zero, $v0
	mtsab $t4, 0x0
	qfsrv $v1, $v1, $v0
	pextlb $v0, $zero, $v1
	pextub $v1, $zero, $v1
	paddh $t2, $t2, $v0
	paddh $t7, $t7, $v1
	paddh $v0, $t0, $t2
	paddh $v1, $t1, $t7
	por $t0, $t2, $zero
	por $t1, $t7, $zero
	paddh $v0, $v0, $t9
	paddh $v1, $v1, $t9
	psrlh $v0, $v0, 0x2
	psrlh $v1, $v1, 0x2
	lq $t2, 0x0($t6)
	lq $t7, 0x10($t6)
	paddh $v0, $v0, $t2
	paddh $v1, $v1, $t7
	pnor $t9, $zero, $zero
	psrlh $t9, $t9, 0xf
	paddh $t2, $v0, $t9
	psrlh $v0, $t2, 0x1
	paddh $t2, $v1, $t9
	psrlh $v1, $t2, 0x1
	sq $v0, 0x0($t6)
	sll $t2, $t8, 0x1
	sq $v1, 0x10($t6)
	bgtz $a3, .L001192d4
	 addu $t6, $t6, $t2
.L00119370:
	addiu $a1, $a1, 0x80
	addiu $a2, $a2, 0x80
	lw $a3, 0xc($a0)
	and $t2, $t3, $a3
	bne $t2, $zero, .L001192d4
	 daddu $t3, $zero, $zero
	jr $ra
	 nop
