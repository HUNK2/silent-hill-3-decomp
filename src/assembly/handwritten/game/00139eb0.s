/* FUN_00139eb0, 488 bytes.
   Kept as assembly: handwritten packet or sort kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl draw_packet_sort_pointers
draw_packet_sort_pointers:
	slti $t7, $s5, 0x3
	addi $t6, $zero, 0x2
	bne $t7, $zero, .L00139f50
	 addu $s2, $zero, $s4
	addiu $s6, $s6, -0x10
	slti $t7, $s5, 0x8
	sw $t0, 0x0($s6)
	sw $t1, 0x4($s6)
	sw $t2, 0x8($s6)
	beq $t7, $zero, .L00139f80
	 sw $ra, 0xc($s6)
	xor $t0, $t0, $t0
.L00139ee0:
	add $t2, $zero, $t0
	addi $t1, $t0, 0x1
	addiu $s3, $s2, 0x8
	lw $t3, 0x4($s2)
.L00139ef0:
	lw $t4, 0x4($s3)
	slt $t7, $t3, $t4
	movn $t2, $t1, $t7
	addi $t1, $t1, 0x1
	movn $t3, $t4, $t7
	bne $t1, $s5, .L00139ef0
	 addiu $s3, $s3, 0x8
	beq $t2, $t0, .L00139f28
	 sll $s3, $t2, 0x3
	addu $s3, $s3, $s4
	ld $t6, 0x0($s2)
	ld $t7, 0x0($s3)
	sd $t6, 0x0($s3)
	sd $t7, 0x0($s2)
.L00139f28:
	addi $t7, $t0, 0x2
	addi $t0, $t0, 0x1
	bne $t7, $s5, .L00139ee0
	 addiu $s2, $s2, 0x8
.L00139f38:
	lwu $ra, 0xc($s6)
	lwu $t0, 0x0($s6)
	lwu $t1, 0x4($s6)
	lwu $t2, 0x8($s6)
	jr $ra
	 addiu $s6, $s6, 0x10
.L00139f50:
	bne $s5, $t6, .L00139f78
	 lw $t6, 0x4($s4)
	lw $t7, 0xc($s4)
	slt $t7, $t6, $t7
	ld $s2, 0x0($s4)
	beq $t7, $zero, .L00139f78
	 ld $s3, 0x8($s4)
	sd $s2, 0x8($s4)
	jr $ra
	 sd $s3, 0x0($s4)
.L00139f78:
	jr $ra
	 nop
.L00139f80:
	srl $t6, $s5, 0x1
	addi $t7, $s5, -0x1
	sll $t6, $t6, 0x3
	sll $t7, $t7, 0x3
	addu $t6, $t6, $s4
	addu $t7, $t7, $s4
	lw $t0, 0x4($s4)
	lw $t1, 0x4($t6)
	lw $t2, 0x4($t7)
	slt $t7, $t0, $t1
	slt $t6, $t1, $t2
	beq $t7, $zero, .L00139fcc
	 slt $t4, $t0, $t2
	bnel $t6, $zero, .L00139fe0
	 addu $t3, $zero, $t1
	bnel $t4, $zero, .L00139fe0
	 addu $t3, $zero, $t2
	b .L00139fe0
	 addu $t3, $zero, $t0
.L00139fcc:
	beql $t6, $zero, .L00139fe0
	 addu $t3, $zero, $t1
	bnel $t4, $zero, .L00139fe0
	 addu $t3, $zero, $t0
	addu $t3, $zero, $t2
.L00139fe0:
	addi $t1, $s5, -0x1
	addu $t0, $zero, $s4
	sll $t1, $t1, 0x3
	add $t2, $zero, $s5
	addu $t1, $t1, $s4
	add $t4, $zero, $zero
.L00139ff8:
	lw $t6, 0x4($t0)
	slt $t7, $t3, $t6
	beq $t7, $zero, .L0013a020
	 nop
	addi $t2, $t2, -0x1
	addiu $t0, $t0, 0x8
	blez $t2, .L0013a068
	 addi $t4, $t4, 0x1
	b .L00139ff8
	 nop
.L0013a020:
	lw $t6, 0x4($t1)
	slt $t7, $t6, $t3
	beq $t7, $zero, .L0013a044
	 nop
	addi $t2, $t2, -0x1
	blez $t2, .L0013a068
	 addiu $t1, $t1, -0x8
	b .L0013a020
	 nop
.L0013a044:
	ld $t6, 0x0($t0)
	ld $t7, 0x0($t1)
	sd $t6, 0x0($t1)
	sd $t7, 0x0($t0)
	addi $t2, $t2, -0x2
	addiu $t0, $t0, 0x8
	addiu $t1, $t1, -0x8
	bgtz $t2, .L00139ff8
	 addi $t4, $t4, 0x1
.L0013a068:
	slti $t7, $t4, 0x2
	sub $t1, $s5, $t4
	bne $t7, $zero, .L0013a080
	 slti $t2, $t1, 0x2
	jal draw_packet_sort_pointers
	 add $s5, $zero, $t4
.L0013a080:
	bne $t2, $zero, .L00139f38
	 addu $s4, $zero, $t0
	lui $ra, %hi(D_00139f38)
	addiu $ra, $ra, %lo(D_00139f38)
	b draw_packet_sort_pointers
	 add $s5, $zero, $t1
