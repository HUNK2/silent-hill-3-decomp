/* FUN_001397f0, 228 bytes.
   Kept as assembly: handwritten packet or sort kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl draw_packet_insert
draw_packet_insert:
	lui $t0, %hi(draw_packet_list)
	addiu $t0, $t0, %lo(draw_packet_list)
	lw $t1, 0x24($t0)
	addiu $t3, $t1, 0x10
	lw $t2, 0x8($t1)
	sw $t3, 0x24($t0)
	lui $t3, 0xffff
	lui $t4, 0x8000
	and $t5, $t2, $t3
	lw $t6, 0x14($t0)
	bne $t5, $t4, .L00139838
	 sh $zero, 0x2($t1)
	andi $t4, $t2, 0xffff
	lw $t5, 0x8($t0)
	xori $t4, $t4, 0xffff
	addi $t2, $t5, 0x2
	b .L00139898
	 sw $t4, 0x8($t1)
.L00139838:
	sltu $t4, $t2, $t6
	bne $t5, $t3, .L00139854
	 lw $t6, 0x18($t0)
	andi $t4, $t2, 0xffff
	addu $t2, $zero, $zero
	b .L00139898
	 sw $t4, 0x8($t1)
.L00139854:
	sltu $t5, $t6, $t2
	bnel $t4, $zero, .L00139860
	 sw $t2, 0x14($t0)
.L00139860:
	lw $t4, 0x10($t0)
	bnel $t5, $zero, .L0013986c
	 sw $t2, 0x18($t0)
.L0013986c:
	subu $t2, $t2, $t4
	sb $zero, 0xb($t1)
	lw $t4, 0xc($t0)
	lw $t5, 0x8($t0)
	blezl $t2, .L00139888
	 addu $t2, $zero, $zero
	srlv $t2, $t2, $t4
.L00139888:
	sltu $t6, $t5, $t2
	bnel $t6, $zero, .L00139894
	 addu $t2, $zero, $t5
.L00139894:
	addiu $t2, $t2, 0x1
.L00139898:
	lw $t3, 0x0($t0)
	sll $t5, $t2, 0x2
	lw $t4, 0x4($t0)
	addu $t3, $t3, $t5
	addu $t4, $t4, $t5
	lw $t6, 0x0($t3)
	beql $t6, $zero, .L001398cc
	 sw $t1, 0x0($t3)
	lw $t5, 0x20($t0)
	lw $t6, 0x0($t4)
	subu $t5, $t1, $t5
	srl $t5, $t5, 0x4
	sh $t5, 0x2($t6)
.L001398cc:
	jr $ra
	 sw $t1, 0x0($t4)
