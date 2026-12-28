/* FUN_00139cc0, 488 bytes.
   Kept as assembly: handwritten packet or sort kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl draw_packet_sort_entries
draw_packet_sort_entries:
	slti $t7, $s5, 0x3
	addi $t6, $zero, 0x2
	bne $t7, $zero, .L00139d60
	 addu $s2, $zero, $s4
	addiu $s6, $s6, -0x10
	slti $t7, $s5, 0x8
	sw $t0, 0x0($s6)
	sw $t1, 0x4($s6)
	sw $t2, 0x8($s6)
	beq $t7, $zero, .L00139d90
	 sw $ra, 0xc($s6)
	xor $t0, $t0, $t0
.L00139cf0:
	add $t2, $zero, $t0
	addi $t1, $t0, 0x1
	addiu $s3, $s2, 0x10
	lw $t3, 0x8($s2)
.L00139d00:
	lw $t4, 0x8($s3)
	slt $t7, $t3, $t4
	movn $t2, $t1, $t7
	addi $t1, $t1, 0x1
	movn $t3, $t4, $t7
	bne $t1, $s5, .L00139d00
	 addiu $s3, $s3, 0x10
	beq $t2, $t0, .L00139d38
	 sll $s3, $t2, 0x4
	addu $s3, $s3, $s4
	lq $t6, 0x0($s2)
	lq $t7, 0x0($s3)
	sq $t6, 0x0($s3)
	sq $t7, 0x0($s2)
.L00139d38:
	addi $t7, $t0, 0x2
	addi $t0, $t0, 0x1
	bne $t7, $s5, .L00139cf0
	 addiu $s2, $s2, 0x10
.L00139d48:
	lwu $ra, 0xc($s6)
	lwu $t0, 0x0($s6)
	lwu $t1, 0x4($s6)
	lwu $t2, 0x8($s6)
	jr $ra
	 addiu $s6, $s6, 0x10
.L00139d60:
	bne $s5, $t6, .L00139d88
	 lw $t6, 0x8($s4)
	lw $t7, 0x18($s4)
	slt $t7, $t6, $t7
	lq $s2, 0x0($s4)
	beq $t7, $zero, .L00139d88
	 lq $s3, 0x10($s4)
	sq $s2, 0x10($s4)
	jr $ra
	 sq $s3, 0x0($s4)
.L00139d88:
	jr $ra
	 nop
.L00139d90:
	srl $t6, $s5, 0x1
	addi $t7, $s5, -0x1
	sll $t6, $t6, 0x4
	sll $t7, $t7, 0x4
	addu $t6, $t6, $s4
	addu $t7, $t7, $s4
	lw $t0, 0x8($s4)
	lw $t1, 0x8($t6)
	lw $t2, 0x8($t7)
	slt $t7, $t0, $t1
	slt $t6, $t1, $t2
	beq $t7, $zero, .L00139ddc
	 slt $t4, $t0, $t2
	bnel $t6, $zero, .L00139df0
	 addu $t3, $zero, $t1
	bnel $t4, $zero, .L00139df0
	 addu $t3, $zero, $t2
	b .L00139df0
	 addu $t3, $zero, $t0
.L00139ddc:
	beql $t6, $zero, .L00139df0
	 addu $t3, $zero, $t1
	bnel $t4, $zero, .L00139df0
	 addu $t3, $zero, $t0
	addu $t3, $zero, $t2
.L00139df0:
	addi $t1, $s5, -0x1
	addu $t0, $zero, $s4
	sll $t1, $t1, 0x4
	add $t2, $zero, $s5
	addu $t1, $t1, $s4
	add $t4, $zero, $zero
.L00139e08:
	lw $t6, 0x8($t0)
	slt $t7, $t3, $t6
	beq $t7, $zero, .L00139e30
	 nop
	addi $t2, $t2, -0x1
	addiu $t0, $t0, 0x10
	blez $t2, .L00139e78
	 addi $t4, $t4, 0x1
	b .L00139e08
	 nop
.L00139e30:
	lw $t6, 0x8($t1)
	slt $t7, $t6, $t3
	beq $t7, $zero, .L00139e54
	 nop
	addi $t2, $t2, -0x1
	blez $t2, .L00139e78
	 addiu $t1, $t1, -0x10
	b .L00139e30
	 nop
.L00139e54:
	lq $t6, 0x0($t0)
	lq $t7, 0x0($t1)
	sq $t6, 0x0($t1)
	sq $t7, 0x0($t0)
	addi $t2, $t2, -0x2
	addiu $t0, $t0, 0x10
	addiu $t1, $t1, -0x10
	bgtz $t2, .L00139e08
	 addi $t4, $t4, 0x1
.L00139e78:
	slti $t7, $t4, 0x2
	sub $t1, $s5, $t4
	bne $t7, $zero, .L00139e90
	 slti $t2, $t1, 0x2
	jal draw_packet_sort_entries
	 add $s5, $zero, $t4
.L00139e90:
	bne $t2, $zero, .L00139d48
	 addu $s4, $zero, $t0
	lui $ra, %hi(D_00139d48)
	addiu $ra, $ra, %lo(D_00139d48)
	b draw_packet_sort_entries
	 add $s5, $zero, $t1
