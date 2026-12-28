/* FUN_00349c40, 132 bytes.
   Kept as assembly: compiled code without an exact C source yet.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_get_osd_entry_address
kernel_get_osd_entry_address:
	addiu $sp, $sp, -32
	addiu $a1, $zero, 38
	sd $s0, 0($sp)
	daddu $s0, $a0, $zero
	sd $ra, 16($sp)
	lui $a0, 0x8007
	jal 0x741e8
	addiu $a0, $a0, 18176
	lui $v0, 0x8007
	lui $a1, 0xffff
	lui $a2, 0x3ff
	lui $a3, 0xc00
	addiu $v1, $v0, 18304
	daddu $a0, $zero, $zero
	ori $a1, $a1, 0xc402
	ori $a2, $a2, 0xffff
.L00349c80:
	lw $v0, 0($v1)
	bnel $s0, $v0, .L00349ca4
	addiu $a0, $a0, 1
	bne $s0, $a1, .L00349cb4
	lw $v0, 4($v1)
	srl $v0, $v0, 0x2
	and $v0, $v0, $a2
	b .L00349cb4
	or $v0, $v0, $a3
.L00349ca4:
	sltiu $v0, $a0, 5
	bnez $v0, .L00349c80
	addiu $v1, $v1, 8
	daddu $v0, $zero, $zero
.L00349cb4:
	ld $ra, 16($sp)
	ld $s0, 0($sp)
	jr $ra
	addiu $sp, $sp, 32
