/* FUN_003495d0, 56 bytes.
   Kept as assembly: compiled code without an exact C source yet.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_get_tlb_entry_address
kernel_get_tlb_entry_address:
	lui $v0, 0x8007
	daddu $a1, $zero, $zero
	addiu $v1, $v0, 21248
	nop
.L003495e0:
	lw $v0, 0($v1)
	bne $a0, $v0, .L003495f4
	addiu $a1, $a1, 1
	jr $ra
	lw $v0, 4($v1)
.L003495f4:
	sltiu $v0, $a1, 6
	bnez $v0, .L003495e0
	addiu $v1, $v1, 8
	jr $ra
	daddu $v0, $zero, $zero
