/* FUN_001585e0, 52 bytes.
   Kept as assembly: handwritten packet or sort kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl message_read_glyph_bits
message_read_glyph_bits:
	addiu $t7, $t5, -0x1e
	bltz $t7, .L00158604
	 nop
	lw $t7, 0x0($t4)
	addiu $t4, $t4, 0x4
	dsll32 $t7, $t7, 0x0
	dsrlv $t7, $t7, $t5
	addiu $t5, $t5, -0x20
	or $t6, $t6, $t7
.L00158604:
	addiu $t5, $t5, 0x3
	andi $t7, $t6, 0x7
	jr $ra
	 dsrl $t6, $t6, 0x3
