/* FUN_00139780, 112 bytes.
   Kept as assembly: handwritten packet or sort kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl draw_packet_add_external_registers
draw_packet_add_external_registers:
	addiu $sp, $sp, -0x50
	lui $t4, %hi(draw_packet_list)
	addiu $t4, $t4, %lo(draw_packet_list)
	sq $t0, 0x0($sp)
	sq $t1, 0x10($sp)
	sq $t2, 0x20($sp)
	sq $t3, 0x30($sp)
	sq $ra, 0x40($sp)
	lw $t4, 0x24($t4)
	dsll32 $t5, $t5, 0x4
	ori $t7, $t7, 0x5000
	dsrl32 $t5, $t5, 0x4
	sh $t7, 0xe($t4)
	lui $t7, 0x2000
	sw $t5, 0x4($t4)
	or $t5, $t5, $t7
	sw $t6, 0x8($t4)
	lhu $t7, 0x2($t5)
	sh $t7, 0x0($t4)
	jal draw_packet_insert
	 sh $t7, 0xc($t4)
	lq $ra, 0x40($sp)
	lq $t3, 0x30($sp)
	lq $t2, 0x20($sp)
	lq $t1, 0x10($sp)
	lq $t0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x50
