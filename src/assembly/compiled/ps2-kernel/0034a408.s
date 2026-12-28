/* FUN_0034a408, 56 bytes.
   Kept as assembly: compiled code without an exact C source yet.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_get_alarm_entry_address
kernel_get_alarm_entry_address:
	lui $v0, 0x8007
	daddu $a1, $zero, $zero
	addiu $v1, $v0, 26384
	nop
.L0034a418:
	lw $v0, 0($v1)
	bne $a0, $v0, .L0034a42c
	addiu $a1, $a1, 1
	jr $ra
	lw $v0, 4($v1)
.L0034a42c:
	sltiu $v0, $a1, 6
	bnez $v0, .L0034a418
	addiu $v1, $v1, 8
	jr $ra
	daddu $v0, $zero, $zero
