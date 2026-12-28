/* FUN_0034a008, 208 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_exec_reset_devices
kernel_exec_reset_devices:
	addiu $sp, $sp, -0x10
	lui $v0, 0x1000
	sd $ra, 0x0($sp)
	addiu $v1, $zero, 0x4
	ori $v0, $v0, 0xf000
	lui $a0, 0x1000
	sw $v1, 0x0($v0)
	ori $a0, $a0, 0xf000
.L0034a028:
	lw $v0, 0x0($a0)
	andi $v0, $v0, 0x4
	nop
	nop
	nop
	beq $v0, $zero, .L0034a028
	 nop
	lui $v0, 0x1000
	addiu $a0, $zero, 0x4
	ori $v0, $v0, 0xf000
	lui $v1, 0x8007
	sw $a0, 0x0($v0)
	lw $v0, 0x4760($v1)
	jalr $v0
	 nop
	lui $v0, 0x8007
	addiu $a1, $zero, 0x2
	lw $v1, 0x4764($v0)
	addiu $a2, $zero, 0x1
	jalr $v1
	 addiu $a0, $zero, 0x1
	lui $v0, 0x8007
	lw $v1, 0x474c($v0)
	jalr $v1
	 ori $a0, $zero, 0xdffd
	lui $v0, 0x8007
	lw $v1, 0x4750($v0)
	jalr $v1
	 nop
	lui $v0, 0x8007
	lw $v1, 0x475c($v0)
	jalr $v1
	 addiu $a0, $zero, 0x7f
	lui $v0, 0x8007
	lw $v1, 0x4754($v0)
	jalr $v1
	 nop
	lui $v0, 0x8007
	lw $v1, 0x4758($v0)
	jalr $v1
	 nop
	ld $ra, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x10
