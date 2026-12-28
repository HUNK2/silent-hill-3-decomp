/* FUN_001d3790, 48 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl model_is_part_visible
model_is_part_visible:
	slti $v0, $a1, 0x40
	bne $v0, $zero, .L001d37a0
	 lq $v1, 0x10($a0)
	pcpyud $v1, $v1, $v1
.L001d37a0:
	addi $v0, $zero, 0x1
	dsllv $v0, $v0, $a1
	and $v0, $v1, $v0
	beq $v0, $zero, .L001d37b8
	 daddu $v0, $zero, $zero
	addiu $v0, $zero, 0x1
.L001d37b8:
	jr $ra
	 nop
