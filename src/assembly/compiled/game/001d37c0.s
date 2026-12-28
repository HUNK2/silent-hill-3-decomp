/* FUN_001d37c0, 28 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl model_change_part_mask
model_change_part_mask:
	lq $a3, 0x10($a0)
	pnor $v1, $zero, $a1
	pand $v1, $a3, $v1
	pand $a1, $a2, $a1
	por $v1, $v1, $a1
	jr $ra
	 sq $v1, 0x10($a0)
