/* FUN_0013a0a0, 116 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl draw_packet_count_buckets
draw_packet_count_buckets:
	lui $t5, %hi(draw_packet_list)
	addiu $t5, $t5, %lo(draw_packet_list)
	lw $t0, 0x8($t5)
	lw $t1, 0x0($t5)
	lw $t3, 0x20($t5)
	addi $t0, $t0, 0x2
	lw $t5, 0x34($t5)
	sll $t6, $t0, 0x2
	sll $t7, $t0, 0x1
	addu $t1, $t1, $t6
	addu $t5, $t5, $t7
.L0013a0cc:
	lw $t2, 0x0($t1)
	xor $t4, $t4, $t4
	beq $t2, $zero, .L0013a0f8
	 nop
.L0013a0dc:
	lh $t6, 0x2($t2)
	addi $t4, $t4, 0x1
	beq $t6, $zero, .L0013a0f8
	 sll $t7, $t6, 0x4
	addu $t2, $t3, $t7
	b .L0013a0dc
	 nop
.L0013a0f8:
	sh $t4, 0x0($t5)
	addi $t0, $t0, -0x1
	addiu $t1, $t1, -0x4
	bgez $t0, .L0013a0cc
	 addiu $t5, $t5, -0x2
	jr $ra
	 nop
