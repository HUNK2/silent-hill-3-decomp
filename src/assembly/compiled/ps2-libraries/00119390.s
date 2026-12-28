/* FUN_00119390, 276 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_mc_chroma_avg_half_xy
mpeg_mc_chroma_avg_half_xy:
	pnor $t9, $zero, $zero
	psrlh $t9, $t9, 0xf
	psllh $t9, $t9, 0x1
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $t6, 0x0($a0)
	lw $t5, 0x4($a0)
	lw $t4, 0x10($a0)
	addiu $t8, $zero, 0x1
	addiu $t3, $zero, 0x1
.L001193b8:
	lw $a3, 0x8($a0)
	ld $t0, 0x0($a1)
	ld $t1, 0x0($a2)
	pcpyld $t0, $t1, $t0
	mtsab $t5, 0x0
	qfsrv $t0, $t0, $t0
	pextlb $t1, $zero, $t0
	addu $a1, $a1, $t4
	ori $t3, $t3, 0x8000
	mtsab $t8, 0x0
	qfsrv $t2, $zero, $t0
	pextlb $t0, $zero, $t2
	beq $a3, $zero, .L0011945c
	 paddh $t7, $t1, $t0
.L001193f0:
	addu $a2, $a2, $t4
	ld $t0, 0x0($a1)
	ld $t1, 0x0($a2)
	pcpyld $t0, $t1, $t0
	mtsab $t5, 0x0
	qfsrv $t0, $t0, $t0
	pextlb $t1, $zero, $t0
	addi $a3, $a3, -0x1
	addu $a1, $a1, $t4
	mtsab $t8, 0x0
	qfsrv $t2, $zero, $t0
	pextlb $t0, $zero, $t2
	paddh $t2, $t1, $t0
	paddh $t1, $t2, $t7
	por $t7, $t2, $zero
	paddh $t2, $t1, $t9
	psrlh $t2, $t2, 0x2
	lq $t0, 0x0($t6)
	paddh $t2, $t2, $t0
	pcgth $t1, $t2, $zero
	psrlh $t1, $t1, 0xf
	paddh $t2, $t2, $t1
	sll $t0, $t4, 0x1
	psrlh $t2, $t2, 0x1
	sq $t2, 0x0($t6)
	bgtz $a3, .L001193f0
	 addu $t6, $t6, $t0
.L0011945c:
	psrah $t2, $t3, 0xf
	addiu $a1, $a1, 0x140
	lw $a3, 0xc($a0)
	addiu $a2, $a2, 0x140
	and $t2, $t2, $a3
	bne $t2, $zero, .L001193f0
	 andi $t3, $t3, 0x7fff
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $t6, 0x0($a0)
	addiu $a1, $a1, 0x40
	addiu $a2, $a2, 0x40
	addiu $t6, $t6, 0x80
	andi $t2, $t3, 0x1
	bne $t2, $zero, .L001193b8
	 andi $t3, $t3, 0xfffe
	jr $ra
	 nop
