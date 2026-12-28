/* FUN_00349f90, 116 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_set_osd_config_param2
kernel_set_osd_config_param2:
	daddu $v1, $a1, $zero
	addu $a1, $v1, $a2
	sltiu $v0, $a1, 0x81
	bne $v0, $zero, .L00349fc4
	 daddu $t1, $a0, $zero
	sltiu $v0, $a2, 0x80
	beq $v0, $zero, .L00349fb8
	 addiu $v0, $zero, 0x80
	b .L00349fc0
	 subu $v1, $v0, $a2
.L00349fb8:
	addiu $a2, $zero, 0x80
	daddu $v1, $zero, $zero
.L00349fc0:
	addu $a1, $v1, $a2
.L00349fc4:
	sltu $v0, $a2, $a1
	beq $v0, $zero, .L00349ffc
	 daddu $a3, $zero, $zero
	lui $t0, 0x8007
	nop
.L00349fd8:
	addu $v0, $t1, $a3
	addiu $v1, $t0, 0x47b0
	addu $v1, $a2, $v1
	lbu $a0, 0x0($v0)
	addiu $a2, $a2, 0x1
	addiu $a3, $a3, 0x1
	sltu $v0, $a2, $a1
	bne $v0, $zero, .L00349fd8
	 sb $a0, 0x0($v1)
.L00349ffc:
	jr $ra
	 nop
