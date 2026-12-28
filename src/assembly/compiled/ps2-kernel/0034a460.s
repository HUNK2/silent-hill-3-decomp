/* FUN_0034a460, 260 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_alarm_make_slot
kernel_alarm_make_slot:
	addiu $sp, $sp, -0x80
	sd $s3, 0x30($sp)
	lui $s3, 0x8007
	sd $s6, 0x60($sp)
	sd $s5, 0x50($sp)
	daddu $s6, $a0, $zero
	sd $s0, 0x0($sp)
	daddu $s5, $a1, $zero
	lw $v0, 0x6700($s3)
	daddu $s0, $zero, $zero
	sd $ra, 0x70($sp)
	sd $s4, 0x40($sp)
	sd $s2, 0x20($sp)
	blez $v0, .L0034a538
	 sd $s1, 0x10($sp)
	lui $s4, 0x8007
	addiu $s2, $zero, 0x14
	nop
.L0034a4a8:
	addiu $s1, $s4, 0x6740
	mult $v0, $s0, $s2
	daddu $a0, $s6, $zero
	addu $v0, $v0, $s1
	jal FUN_00076038
	 lhu $a1, 0x0($v0)
	slt $v0, $s5, $v0
	beq $v0, $zero, .L0034a528
	 lw $v0, 0x6700($s3)
	addiu $a0, $v0, -0x1
	slt $v1, $a0, $s0
	bne $v1, $zero, .L0034a538
	 mult $v0, $a0, $s2
	addu $v1, $v0, $s1
.L0034a4e0:
	ldl $a1, 0x7($v1)
	ldr $a1, 0x0($v1)
	ldl $a2, 0xf($v1)
	ldr $a2, 0x8($v1)
	lw $a3, 0x10($v1)
	sdl $a1, 0x1b($v1)
	sdr $a1, 0x14($v1)
	sdl $a2, 0x23($v1)
	sdr $a2, 0x1c($v1)
	sw $a3, 0x24($v1)
	addiu $a0, $a0, -0x1
	addiu $v1, $v1, -0x14
	slt $v0, $a0, $s0
	nop
	beq $v0, $zero, .L0034a4e0
	 nop
	b .L0034a53c
	 daddu $v0, $s0, $zero
.L0034a528:
	addiu $s0, $s0, 0x1
	slt $v0, $s0, $v0
	bne $v0, $zero, .L0034a4a8
	 addiu $s2, $zero, 0x14
.L0034a538:
	daddu $v0, $s0, $zero
.L0034a53c:
	ld $ra, 0x70($sp)
	ld $s6, 0x60($sp)
	ld $s5, 0x50($sp)
	ld $s4, 0x40($sp)
	ld $s3, 0x30($sp)
	ld $s2, 0x20($sp)
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x80
