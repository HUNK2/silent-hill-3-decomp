/* FUN_0015c310, 248 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl message_write_glyph_packet
message_write_glyph_packet:
	lui $v1, %hi(D_01d30554)
	addiu $v1, $v1, %lo(D_01d30554)
	lhu $t0, 0x0($a0)
	lhu $t1, 0x2($a0)
	lw $t2, 0x4($v1)
	lw $t3, 0x8($v1)
	add $t0, $t0, $t2
	add $t1, $t1, $t3
	lhu $t2, 0x4($a0)
	lhu $t3, 0x6($a0)
	add $t2, $t0, $t2
	add $t3, $t1, $t3
	slti $t4, $t2, 0x7000
	slti $t5, $t3, 0x7000
	ori $t6, $zero, 0x9000
	ori $t7, $zero, 0x9000
	bne $t4, $zero, .L0015c400
	 slt $t6, $t6, $t0
	bne $t5, $zero, .L0015c400
	 slt $t7, $t7, $t1
	bne $t6, $zero, .L0015c400
	 lw $t4, 0x0($v1)
	bne $t7, $zero, .L0015c400
	 lw $t5, 0xc($v1)
	lwu $t6, 0xc($a0)
	lwu $t7, 0x10($a0)
	add $t5, $t5, $a1
	sd $t6, 0x0($t4)
	sd $t7, 0x28($t4)
	pextlh $t6, $t1, $t0
	pextlh $t7, $t1, $t2
	pextlw $t6, $t5, $t6
	pextlw $t7, $t5, $t7
	sd $t6, 0x10($t4)
	sd $t7, 0x20($t4)
	pextlh $t6, $t3, $t0
	pextlh $t7, $t3, $t2
	pextlw $t6, $t5, $t6
	pextlw $t7, $t5, $t7
	sd $t6, 0x38($t4)
	sd $t7, 0x48($t4)
	lhu $t0, 0x8($a0)
	lhu $t1, 0xa($a0)
	sll $t0, $t0, 0x4
	sll $t1, $t1, 0x4
	lhu $t2, 0x14($a0)
	lhu $t3, 0x16($a0)
	add $t2, $t0, $t2
	add $t3, $t1, $t3
	addi $t5, $t3, -0x8
	pextlh $t6, $t1, $t0
	pextlh $t7, $t1, $t2
	sd $t6, 0x8($t4)
	sd $t7, 0x18($t4)
	pextlh $t6, $t5, $t0
	pextlh $t7, $t3, $t2
	sd $t6, 0x30($t4)
	sd $t7, 0x40($t4)
	addiu $t4, $t4, 0x50
	sw $t4, 0x0($v1)
.L0015c400:
	jr $ra
	 nop
