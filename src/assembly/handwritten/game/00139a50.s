/* FUN_00139a50, 620 bytes.
   Kept as assembly: handwritten packet or sort kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl draw_packet_build_chain
draw_packet_build_chain:
	addiu $sp, $sp, -0x90
	sq $s0, 0x0($sp)
	sq $s1, 0x10($sp)
	sq $s2, 0x20($sp)
	sq $s3, 0x30($sp)
	sq $s4, 0x40($sp)
	sq $s5, 0x50($sp)
	sq $s6, 0x60($sp)
	sq $s7, 0x70($sp)
	sq $ra, 0x80($sp)
	lui $s0, %hi(draw_packet_list)
	addiu $s0, $s0, %lo(draw_packet_list)
	lui $s7, 0x7000
	lw $t0, 0x8($s0)
	lw $t1, 0x0($s0)
	addi $t0, $t0, 0x2
	lw $t4, 0x2c($s0)
	sll $t6, $t0, 0x2
	addu $t5, $zero, $zero
	addu $t1, $t1, $t6
.L00139aa0:
	sll $t6, $t0, 0x1
	lw $t2, 0x0($t1)
	lw $t7, 0x34($s0)
	beq $t2, $zero, .L00139c70
	 xor $s1, $s1, $s1
	addu $t7, $t7, $t6
	addu $t3, $zero, $s7
	lh $t6, 0x0($t7)
	slti $t7, $t6, 0x200
	lw $s2, 0x20($s0)
	beq $t7, $zero, .L00139b70
	 slti $t6, $t6, 0x400
.L00139ad0:
	lq $t6, 0x0($t2)
	addiu $t7, $zero, 0x3000
	srl $s3, $t6, 0x10
	sq $t6, 0x0($t3)
	andi $s3, $s3, 0xffff
	sh $t7, 0x2($t3)
	beq $s3, $zero, .L00139b00
	 addi $s1, $s1, 0x1
	sll $s3, $s3, 0x4
	addiu $t3, $t3, 0x10
	b .L00139ad0
	 addu $t2, $s2, $s3
.L00139b00:
	slti $t6, $s1, 0x2
	bne $t6, $zero, .L00139b20
	 addiu $s6, $s7, 0x3ff0
	addu $s4, $zero, $s7
	sq $t4, 0x0($s6)
	jal draw_packet_sort_entries
	 add $s5, $zero, $s1
	lq $t4, 0x0($s6)
.L00139b20:
	addu $t3, $zero, $s7
	add $s3, $zero, $s1
	lw $s2, 0x28($s0)
.L00139b2c:
	lbu $t6, 0xe($t3)
	beq $t6, $zero, .L00139b50
	 sll $t7, $t6, 0x4
	beq $t6, $t5, .L00139b50
	 add $t7, $s2, $t7
	lq $t7, 0x0($t7)
	add $t5, $zero, $t6
	sq $t7, 0x0($t4)
	addiu $t4, $t4, 0x10
.L00139b50:
	lq $t7, 0x0($t3)
	addi $s3, $s3, -0x1
	addiu $t3, $t3, 0x10
	sq $t7, 0x0($t4)
	bne $s3, $zero, .L00139b2c
	 addiu $t4, $t4, 0x10
	b .L00139c70
	 nop
.L00139b70:
	beq $t6, $zero, .L00139c1c
	 nop
.L00139b78:
	lw $t6, 0x8($t2)
	sw $t2, 0x0($t3)
	lh $s3, 0x2($t2)
	sw $t6, 0x4($t3)
	beq $s3, $zero, .L00139ba0
	 addi $s1, $s1, 0x1
	sll $s3, $s3, 0x4
	addiu $t3, $t3, 0x8
	b .L00139b78
	 addu $t2, $s2, $s3
.L00139ba0:
	slti $t6, $s1, 0x2
	bne $t6, $zero, .L00139bc0
	 addiu $s6, $s7, 0x3ff0
	addu $s4, $zero, $s7
	sq $t4, 0x0($s6)
	jal draw_packet_sort_pointers
	 add $s5, $zero, $s1
	lq $t4, 0x0($s6)
.L00139bc0:
	addu $t3, $zero, $s7
	add $s3, $zero, $s1
	lw $s2, 0x28($s0)
.L00139bcc:
	lw $t2, 0x0($t3)
	lbu $t6, 0xe($t2)
	beq $t6, $zero, .L00139bf4
	 sll $t7, $t6, 0x4
	beq $t6, $t5, .L00139bf4
	 add $t7, $s2, $t7
	lq $t7, 0x0($t7)
	add $t5, $zero, $t6
	sq $t7, 0x0($t4)
	addiu $t4, $t4, 0x10
.L00139bf4:
	lq $t7, 0x0($t2)
	addi $s3, $s3, -0x1
	addiu $t6, $zero, 0x3000
	sq $t7, 0x0($t4)
	addiu $t3, $t3, 0x8
	sh $t6, 0x2($t4)
	bne $s3, $zero, .L00139bcc
	 addiu $t4, $t4, 0x10
	b .L00139c70
	 nop
.L00139c1c:
	lw $s2, 0x28($s0)
	lw $t3, 0x20($s0)
.L00139c24:
	lbu $t6, 0xe($t2)
	beq $t6, $zero, .L00139c48
	 sll $t7, $t6, 0x4
	beq $t6, $t5, .L00139c48
	 add $t7, $s2, $t7
	lq $t7, 0x0($t7)
	add $t5, $zero, $t6
	sq $t7, 0x0($t4)
	addiu $t4, $t4, 0x10
.L00139c48:
	lq $t7, 0x0($t2)
	lh $s3, 0x2($t2)
	addiu $t6, $zero, 0x3000
	sq $t7, 0x0($t4)
	sh $t6, 0x2($t4)
	beq $s3, $zero, .L00139c70
	 addiu $t4, $t4, 0x10
	sll $s3, $s3, 0x4
	b .L00139c24
	 addu $t2, $t3, $s3
.L00139c70:
	addi $t0, $t0, -0x1
	bgez $t0, .L00139aa0
	 addiu $t1, $t1, -0x4
	lw $v0, 0x2c($s0)
	sw $t4, 0x30($s0)
	beql $t4, $v0, .L00139c90
	 addu $v0, $zero, $zero
	sw $t4, 0x2c($s0)
.L00139c90:
	lq $ra, 0x80($sp)
	lq $s7, 0x70($sp)
	lq $s6, 0x60($sp)
	lq $s5, 0x50($sp)
	lq $s4, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x90
