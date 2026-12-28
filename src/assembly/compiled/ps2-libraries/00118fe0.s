/* FUN_00118fe0, 228 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_mc_chroma_avg_half_y
mpeg_mc_chroma_avg_half_y:
	pnor $t9, $zero, $zero
	psrlh $t9, $t9, 0xf
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $t6, 0x0($a0)
	lw $t5, 0x4($a0)
	lw $t4, 0x10($a0)
	addiu $t3, $zero, 0x1
	sll $t8, $t4, 0x1
	mtsab $t5, 0x0
.L00119008:
	lw $a3, 0x8($a0)
	ld $t0, 0x0($a1)
	ld $t1, 0x0($a2)
	pcpyld $t0, $t1, $t0
	qfsrv $t0, $t0, $t0
	ori $t3, $t3, 0x8000
	beq $a3, $zero, .L0011907c
	 pextlb $t7, $zero, $t0
.L00119028:
	addu $a1, $a1, $t4
	addu $a2, $a2, $t4
	ld $t0, 0x0($a1)
	ld $t1, 0x0($a2)
	pcpyld $t0, $t1, $t0
	qfsrv $t0, $t0, $t0
	pextlb $t2, $zero, $t0
	addi $a3, $a3, -0x1
	paddh $t1, $t2, $t7
	por $t7, $t2, $zero
	paddh $t2, $t1, $t9
	psrlh $t2, $t2, 0x1
	lq $t0, 0x0($t6)
	paddh $t2, $t2, $t0
	pcgth $t1, $t2, $zero
	psrlh $t1, $t1, 0xf
	paddh $t2, $t2, $t1
	psrlh $t2, $t2, 0x1
	sq $t2, 0x0($t6)
	bgtz $a3, .L00119028
	 addu $t6, $t6, $t8
.L0011907c:
	psrah $t2, $t3, 0xf
	addiu $a1, $a1, 0x140
	lw $a3, 0xc($a0)
	addiu $a2, $a2, 0x140
	and $t2, $t2, $a3
	bne $t2, $zero, .L00119028
	 andi $t3, $t3, 0x7fff
	lw $a1, 0x14($a0)
	lw $a2, 0x18($a0)
	lw $t6, 0x0($a0)
	addiu $a1, $a1, 0x40
	addiu $a2, $a2, 0x40
	addiu $t6, $t6, 0x80
	andi $t2, $t3, 0x1
	bne $t2, $zero, .L00119008
	 andi $t3, $t3, 0xfffe
	jr $ra
	 nop
