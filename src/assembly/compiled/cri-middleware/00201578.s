/* FUN_00201578, 244 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl adxdec_exec_handle
adxdec_exec_handle:
	addiu $sp, $sp, -0x40
	sd $s0, 0x20($sp)
	daddu $s0, $a0, $zero
	sd $s1, 0x28($sp)
	addiu $s1, $zero, 0x1
	sd $ra, 0x30($sp)
	lw $v1, 0xc($s0)
	bne $v1, $s1, .L002015a8
	 addiu $v0, $zero, 0x2
	addiu $v1, $zero, 0x2
	sw $v0, 0xc($s0)
	addiu $v0, $zero, 0x2
.L002015a8:
	bnel $v1, $v0, .L0020165c
	 ld $s0, 0x20($sp)
	lw $v0, 0x14($s0)
	bnel $v0, $s1, .L002015f0
	 lh $v1, 0x36($s0)
	lw $a0, 0x18($s0)
	addiu $a3, $s0, 0x28
	lw $a1, 0x1c($s0)
	addiu $t2, $s0, 0x34
	lw $a2, 0x20($s0)
	lh $t0, 0x30($s0)
	lh $t1, 0x32($s0)
	lh $t3, 0x36($s0)
	lh $v0, 0x38($s0)
	jal adx_decode_mono_keyed
	 sw $v0, 0x0($sp)
	b .L00201650
	 sw $v0, 0x10($s0)
.L002015f0:
	addiu $t4, $s0, 0x34
	lw $a0, 0x18($s0)
	addiu $a3, $s0, 0x28
	lw $a1, 0x1c($s0)
	addiu $t1, $s0, 0x2c
	lw $a2, 0x20($s0)
	lw $t0, 0x24($s0)
	lh $t2, 0x30($s0)
	lh $t3, 0x32($s0)
	lh $v0, 0x38($s0)
	sw $v1, 0x8($sp)
	sw $t4, 0x0($sp)
	jal adx_decode_stereo_keyed_select
	 sw $v0, 0x10($sp)
	srl $v1, $v0, 0x1f
	sw $v0, 0x10($s0)
	addu $v1, $v0, $v1
	sra $v1, $v1, 0x1
	sll $v1, $v1, 0x1
	subu $v0, $v0, $v1
	bne $v0, $s1, .L00201654
	 addiu $v0, $zero, 0x3
	jal adxdec_set_odd_block_flag
	 nop
.L00201650:
	addiu $v0, $zero, 0x3
.L00201654:
	sw $v0, 0xc($s0)
	ld $s0, 0x20($sp)
.L0020165c:
	ld $s1, 0x28($sp)
	ld $ra, 0x30($sp)
	jr $ra
	 addiu $sp, $sp, 0x40
