/* FUN_001f3eb8, 252 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl adxb_decode_header_au
adxb_decode_header_au:
	addiu $sp, $sp, -0x60
	addiu $v0, $zero, 0x1
	sd $s0, 0x30($sp)
	daddu $s0, $a0, $zero
	sd $s1, 0x38($sp)
	addiu $s1, $s0, 0xe
	sd $s2, 0x40($sp)
	addiu $s2, $s0, 0x10
	sd $s3, 0x48($sp)
	addiu $s3, $s0, 0xf
	sd $ra, 0x50($sp)
	daddu $a0, $a1, $zero
	sh $v0, 0x2($s0)
	addiu $v0, $s0, 0x18
	daddu $a1, $a2, $zero
	addiu $a2, $sp, 0x20
	addiu $v1, $sp, 0x24
	addiu $a3, $s0, 0xc
	addiu $t0, $s0, 0xd
	daddu $t1, $s3, $zero
	daddu $t2, $s1, $zero
	addiu $t3, $s0, 0x14
	sw $v0, 0x0($sp)
	sw $v1, 0x10($sp)
	jal adxb_read_au_info
	 sw $s2, 0x8($sp)
	bgezl $v0, .L001f3f30
	 sw $zero, 0x34($s0)
	b .L001f3f98
	 daddu $v0, $zero, $zero
.L001f3f30:
	sw $zero, 0x30($s0)
	sw $zero, 0x2c($s0)
	sw $zero, 0x28($s0)
	sw $zero, 0x20($s0)
	sh $zero, 0x1c($s0)
	sh $zero, 0x26($s0)
	sh $zero, 0x24($s0)
	lw $a1, 0x3c($s0)
	lb $v0, 0x0($s1)
	lhu $a0, 0x24($sp)
	sw $v0, 0x50($s0)
	lw $a2, 0x40($s0)
	lb $v1, 0x0($s3)
	lh $v0, 0x20($sp)
	sw $v1, 0x54($s0)
	addiu $v1, $zero, 0x4
	lw $a3, 0x44($s0)
	sh $a0, 0x9a($s0)
	lw $a0, 0x0($s2)
	sw $a1, 0x5c($s0)
	sh $v1, 0x98($s0)
	sw $a0, 0x58($s0)
	sw $a2, 0x60($s0)
	sw $a3, 0x64($s0)
	sw $zero, 0x8c($s0)
	sw $zero, 0x88($s0)
.L001f3f98:
	ld $s0, 0x30($sp)
	ld $s1, 0x38($sp)
	ld $s2, 0x40($sp)
	ld $s3, 0x48($sp)
	ld $ra, 0x50($sp)
	jr $ra
	 addiu $sp, $sp, 0x60
