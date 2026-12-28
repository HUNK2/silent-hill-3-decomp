/* FUN_0034a890, 480 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_alarm_interrupt_handler
kernel_alarm_interrupt_handler:
	addiu $sp, $sp, -0xb0
	daddu $t0, $zero, $zero
	sd $ra, 0xa0($sp)
	sd $s7, 0x90($sp)
	sd $s6, 0x80($sp)
	sd $s5, 0x70($sp)
	sd $s4, 0x60($sp)
	sd $s3, 0x50($sp)
	sd $s2, 0x40($sp)
	sd $s1, 0x30($sp)
	sd $s0, 0x20($sp)
	lui $s1, 0x8007
	lui $s2, 0x8007
	nop
.L0034a8c8:
	lw $v0, 0x6700($s1)
	slt $v0, $t0, $v0
	beq $v0, $zero, .L0034a8fc
	 addiu $v1, $zero, 0x14
	addiu $a0, $s2, 0x6740
	mult $v1, $t0, $v1
	lhu $a1, 0x6740($s2)
	addu $v1, $v1, $a0
	lhu $v0, 0x0($v1)
	beq $a1, $v0, .L0034a8c8
	 addiu $t0, $t0, 0x1
	jal FUN_00076460
	 daddu $a0, $v0, $zero
.L0034a8fc:
	lui $v0, 0x8007
	daddu $s6, $s1, $zero
	addiu $s4, $v0, 0x6740
	addiu $s3, $zero, 0x14
	lui $s5, 0x8007
	b .L0034a924
	 addiu $s7, $zero, 0x1
.L0034a918:
	lhu $v0, 0x6740($s2)
	bne $v1, $v0, .L0034aa18
	 lw $v0, 0x6700($s1)
.L0034a924:
	lw $v0, 0x6700($s6)
	daddu $t0, $zero, $zero
	addiu $a2, $s2, 0x6740
	ldl $v1, 0x7($a2)
	ldr $v1, 0x0($a2)
	ldl $a0, 0xf($a2)
	ldr $a0, 0x8($a2)
	lw $a1, 0x10($a2)
	sdl $v1, 0x7($sp)
	sdr $v1, 0x0($sp)
	sdl $a0, 0xf($sp)
	sdr $a0, 0x8($sp)
	sw $a1, 0x10($sp)
	addiu $v0, $v0, -0x1
	blez $v0, .L0034a9c8
	 sw $v0, 0x6700($s6)
	lw $t1, 0x6700($s1)
	lw $t2, 0x10($sp)
	lw $a2, 0x4($sp)
	lhu $a3, 0x0($sp)
	nop
.L0034a978:
	mult $v1, $t0, $s3
	addiu $v0, $t0, 0x1
	daddu $t0, $v0, $zero
	addu $a1, $v1, $s4
	mult $v1, $v0, $s3
	addu $a0, $v1, $s4
	ldl $t3, 0x7($a0)
	ldr $t3, 0x0($a0)
	ldl $t4, 0xf($a0)
	ldr $t4, 0x8($a0)
	lw $t5, 0x10($a0)
	sdl $t3, 0x7($a1)
	sdr $t3, 0x0($a1)
	sdl $t4, 0xf($a1)
	sdr $t4, 0x8($a1)
	slt $v1, $t0, $t1
	bne $v1, $zero, .L0034a978
	 sw $t5, 0x10($a1)
	b .L0034a9d4
	 nop
.L0034a9c8:
	lw $t2, 0x10($sp)
	lw $a2, 0x4($sp)
	lhu $a3, 0x0($sp)
.L0034a9d4:
	daddu $s0, $gp, $zero
	daddu $gp, $t2, $zero
	ld $v1, 0x6708($s5)
	dsllv $v0, $s7, $a2
	nor $v0, $zero, $v0
	lui $a0, 0x8
	and $v1, $v1, $v0
	lw $a1, 0x8($sp)
	lw $t0, 0xc($sp)
	ori $a0, $a0, 0x2000
	jal FUN_00076680
	 sd $v1, 0x6708($s5)
	daddu $gp, $s0, $zero
	lw $v0, 0x6700($s1)
	bgtz $v0, .L0034a918
	 lhu $v1, 0x0($sp)
	lw $v0, 0x6700($s1)
.L0034aa18:
	blez $v0, .L0034aa30
	 addiu $v1, $zero, 0x483
	jal FUN_00076460
	 lhu $a0, 0x6740($s2)
	b .L0034aa3c
	 nop
.L0034aa30:
	lui $v0, 0xb000
	ori $v0, $v0, 0x1810
	sw $v1, 0x0($v0)
.L0034aa3c:
	sync.l
	ei
	ld $ra, 0xa0($sp)
	ld $s7, 0x90($sp)
	ld $s6, 0x80($sp)
	ld $s5, 0x70($sp)
	ld $s4, 0x60($sp)
	ld $s3, 0x50($sp)
	ld $s2, 0x40($sp)
	ld $s1, 0x30($sp)
	ld $s0, 0x20($sp)
	jr $ra
	 addiu $sp, $sp, 0xb0
