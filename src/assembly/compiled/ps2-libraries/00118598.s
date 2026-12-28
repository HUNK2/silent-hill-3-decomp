/* FUN_00118598, 728 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
/* PART 0x00118598 */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_mc_reconstruct
mpeg_mc_reconstruct:
	addiu $sp, $sp, -0xb0
	addiu $v0, $zero, 0x140
	sw $a1, 0x0($sp)
	sd $s4, 0x50($sp)
	mult $a1, $a1, $v0
	sd $ra, 0xa0($sp)
	sd $s8, 0x90($sp)
	daddu $s4, $a0, $zero
	sd $s7, 0x80($sp)
	sd $s6, 0x70($sp)
	sd $s5, 0x60($sp)
	addu $v0, $s4, $a1
	sd $s3, 0x40($sp)
	sd $s2, 0x30($sp)
	sd $s1, 0x20($sp)
	sd $s0, 0x10($sp)
	lw $v1, 0x6c8($v0)
	beq $v1, $zero, .L0011867c
	 addiu $v0, $s4, 0x6bc
	sw $v0, 0x4($sp)
	addu $v0, $v0, $a1
	lw $v1, 0x0($v0)
	blez $v1, .L0011868c
	 daddu $s5, $zero, $zero
	addiu $v1, $s4, 0x6c0
	addiu $s7, $s4, 0x5b8
	sw $v1, 0x8($sp)
	addiu $s6, $s4, 0x5c8
	addiu $s8, $s4, 0x6b8
	lw $v0, 0x0($sp)
.L00118610:
	addiu $s1, $zero, 0x140
	addiu $s3, $zero, 0x1c
	sll $s0, $s5, 0x2
	mult $s1, $v0, $s1
	mult1 $s3, $s5, $s3
	addiu $s5, $s5, 0x1
	addu $s0, $s0, $s1
	addiu $s2, $s1, 0x590
	addu $v0, $s7, $s0
	addu $s2, $s4, $s2
	addiu $a0, $s3, 0x48
	lw $v1, 0x0($v0)
	jalr $v1
	 addu $a0, $s2, $a0
	addu $s0, $s6, $s0
	addiu $s3, $s3, 0xb8
	lw $v0, 0x0($s0)
	jalr $v0
	 addu $a0, $s2, $s3
	lw $v1, 0x4($sp)
	addu $s1, $v1, $s1
	lw $v0, 0x0($s1)
	slt $v0, $s5, $v0
	bne $v0, $zero, .L00118610
	 lw $v0, 0x0($sp)
	b .L0011869c
	 lw $v1, 0x0($sp)
.L0011867c:
	addiu $v0, $s4, 0x6c0
	addiu $s8, $s4, 0x6b8
	b .L00118698
	 sw $v0, 0x8($sp)
.L0011868c:
	addiu $v1, $s4, 0x6c0
	addiu $s8, $s4, 0x6b8
	sw $v1, 0x8($sp)
.L00118698:
	lw $v1, 0x0($sp)
.L0011869c:
	addiu $v0, $zero, 0x140
	mult $a0, $v1, $v0
	lw $v0, 0x8($sp)
	addu $v1, $v0, $a0
	lw $v0, 0x0($v1)
	beq $v0, $zero, .L001186d0
	 addu $v0, $s4, $a0
	lw $v1, 0x6cc($v0)
	beq $v1, $zero, .L001186d0
	 lui $a1, %hi(D_003bbd28)
	daddu $a0, $s4, $zero
	jal mpeg_report_error
	 addiu $a1, $a1, %lo(D_003bbd28)
.L001186d0:
	lw $v1, 0x0($sp)
	addiu $v0, $zero, 0x140
	mult $a1, $v1, $v0
	lw $v0, 0x8($sp)
	addu $v1, $v0, $a1
	lw $v0, 0x0($v1)
	beq $v0, $zero, .L00118730
	 addu $v0, $s4, $a1
	addu $v0, $s8, $a1
	addu $v1, $s4, $a1
	lw $a0, 0x0($v0)
	lw $a1, 0x594($v1)
	ld $ra, 0xa0($sp)
	ld $s8, 0x90($sp)
	ld $s7, 0x80($sp)
	ld $s6, 0x70($sp)
	ld $s5, 0x60($sp)
	ld $s4, 0x50($sp)
	ld $s3, 0x40($sp)
	ld $s2, 0x30($sp)
	ld $s1, 0x20($sp)
	ld $s0, 0x10($sp)
	j .L00119508
	 addiu $sp, $sp, 0xb0
.L00118730:
	lw $v1, 0x6cc($v0)
	beq $v1, $zero, .L00118774
	 addu $v0, $s8, $a1
	ld $ra, 0xa0($sp)
	lw $a1, 0x81c($s4)
	lw $a0, 0x0($v0)
	ld $s8, 0x90($sp)
	ld $s7, 0x80($sp)
	ld $s6, 0x70($sp)
	ld $s5, 0x60($sp)
	ld $s4, 0x50($sp)
	ld $s3, 0x40($sp)
	ld $s2, 0x30($sp)
	ld $s1, 0x20($sp)
	ld $s0, 0x10($sp)
	j .L00119508
	 addiu $sp, $sp, 0xb0
.L00118774:
	addu $v1, $s4, $a1
	lw $a1, 0x81c($s4)
	lw $a0, 0x0($v0)
	lw $a2, 0x594($v1)
	ld $ra, 0xa0($sp)
	ld $s8, 0x90($sp)
	ld $s7, 0x80($sp)
	ld $s6, 0x70($sp)
	ld $s5, 0x60($sp)
	ld $s4, 0x50($sp)
	ld $s3, 0x40($sp)
	ld $s2, 0x30($sp)
	ld $s1, 0x20($sp)
	ld $s0, 0x10($sp)
	j .L001194a8
	 addiu $sp, $sp, 0xb0
/* PART 0x001194a8 */
	.text
	.set noreorder
	.set noat
	.set nomacro
.L001194a8:
	addiu $t4, $zero, 0x18
	lui $t2, %hi(D_00119550)
	addiu $t2, $t2, %lo(D_00119550)
	lq $t3, 0x0($t2)
.L001194b8:
	lq $t0, 0x0($a1)
	addi $t4, $t4, -0x1
	lq $t5, 0x0($a2)
	addiu $a0, $a0, 0x10
	lq $t1, 0x10($a1)
	paddh $t0, $t0, $t5
	lq $v0, 0x10($a2)
	pminh $t0, $t0, $t3
	paddh $t1, $t1, $v0
	pmaxh $t0, $t0, $zero
	pminh $t1, $t1, $t3
	addiu $a1, $a1, 0x20
	pmaxh $t1, $t1, $zero
	addiu $a2, $a2, 0x20
	ppacb $t2, $t1, $t0
	bne $t4, $zero, .L001194b8
	 sq $t2, -0x10($a0)
	jr $ra
	 nop
	nop
.L00119508:
	addiu $t4, $zero, 0x18
	lui $t2, %hi(D_00119550)
	addiu $t2, $t2, %lo(D_00119550)
	lq $t3, 0x0($t2)
.L00119518:
	lq $t0, 0x0($a1)
	addi $t4, $t4, -0x1
	pminh $t0, $t0, $t3
	lq $t1, 0x10($a1)
	pmaxh $t0, $t0, $zero
	pminh $t1, $t1, $t3
	addiu $a1, $a1, 0x20
	pmaxh $t1, $t1, $zero
	addiu $a0, $a0, 0x10
	ppacb $t2, $t1, $t0
	bne $t4, $zero, .L00119518
	 sq $t2, -0x10($a0)
	nop
	nop
/* A constant, loaded above as data. */
D_00119550:
	.word 0x00ff00ff, 0x00ff00ff, 0x00ff00ff, 0x00ff00ff
	jr $ra
	 nop
