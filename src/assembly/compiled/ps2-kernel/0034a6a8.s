/* FUN_0034a6a8, 416 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_release_alarm
kernel_release_alarm:
	addiu $sp, $sp, -0x30
	lui $t4, 0x8007
	sd $s1, 0x10($sp)
	daddu $t5, $a0, $zero
	lw $v0, 0x6700($t4)
	daddu $s1, $t4, $zero
	sd $ra, 0x20($sp)
	addiu $a2, $zero, -0x1
	blez $v0, .L0034a82c
	 sd $s0, 0x0($sp)
	blez $v0, .L0034a82c
	 daddu $t0, $zero, $zero
	lui $t3, 0x8007
	addiu $v1, $zero, 0x14
.L0034a6e0:
	addiu $a1, $t3, 0x6740
	mult $a0, $t0, $v1
	addu $v0, $a1, $a0
	lw $v1, 0x4($v0)
	bne $t5, $v1, .L0034a81c
	 lw $v0, 0x6700($t4)
	lui $v1, 0xb000
	addu $a0, $a0, $a1
	ori $v1, $v1, 0x1820
	lhu $a1, 0x0($a0)
	lw $v0, 0x0($v1)
	bne $a1, $v0, .L0034a730
	 addiu $v1, $zero, 0x14
	lui $v0, 0x1000
	ori $v0, $v0, 0xf000
	lw $v1, 0x0($v0)
	andi $v1, $v1, 0x1000
	bne $v1, $zero, .L0034a834
	 addiu $v0, $zero, -0x1
	addiu $v1, $zero, 0x14
.L0034a730:
	lw $t1, 0x6700($t4)
	mult $v1, $t0, $v1
	addiu $a0, $t3, 0x6740
	addiu $v0, $t1, -0x1
	daddu $a3, $t0, $zero
	slt $v0, $t0, $v0
	addu $v1, $v1, $a0
	beq $v0, $zero, .L0034a7b4
	 lhu $s0, 0x2($v1)
	lui $t2, 0x8007
.L0034a758:
	addiu $v1, $a3, 0x1
	addiu $a1, $zero, 0x14
	mult $v0, $v1, $a1
	mult $a0, $a3, $a1
	addiu $a2, $t3, 0x6740
	daddu $a3, $v1, $zero
	addu $a1, $v0, $a2
	addu $a0, $a0, $a2
	addiu $v0, $t1, -0x1
	ldl $v1, 0x7($a1)
	ldr $v1, 0x0($a1)
	ldl $a2, 0xf($a1)
	ldr $a2, 0x8($a1)
	lw $t6, 0x10($a1)
	sdl $v1, 0x7($a0)
	sdr $v1, 0x0($a0)
	sdl $a2, 0xf($a0)
	sdr $a2, 0x8($a0)
	slt $v0, $a3, $v0
	bne $v0, $zero, .L0034a758
	 sw $t6, 0x10($a0)
	b .L0034a7bc
	 addiu $v0, $zero, 0x1
.L0034a7b4:
	lui $t2, 0x8007
	addiu $v0, $zero, 0x1
.L0034a7bc:
	lw $a0, 0x6700($t4)
	ld $v1, 0x6708($t2)
	dsllv $v0, $v0, $t5
	nor $v0, $zero, $v0
	addiu $a0, $a0, -0x1
	and $v1, $v1, $v0
	sw $a0, 0x6700($t4)
	bne $t0, $zero, .L0034a7e8
	 sd $v1, 0x6708($t2)
	jal FUN_00076460
	 lhu $a0, 0x6740($t3)
.L0034a7e8:
	lw $v0, 0x6700($s1)
	bne $v0, $zero, .L0034a800
	 addiu $v1, $zero, 0x83
	lui $v0, 0xb000
	ori $v0, $v0, 0x1810
	sw $v1, 0x0($v0)
.L0034a800:
	lui $v0, 0xb000
	daddu $a0, $s0, $zero
	ori $v0, $v0, 0x1800
	jal FUN_00076038
	 lw $a1, 0x0($v0)
	b .L0034a82c
	 subu $a2, $v0, $s0
.L0034a81c:
	addiu $t0, $t0, 0x1
	slt $v0, $t0, $v0
	bne $v0, $zero, .L0034a6e0
	 addiu $v1, $zero, 0x14
.L0034a82c:
	sync.l
	daddu $v0, $a2, $zero
.L0034a834:
	ld $ra, 0x20($sp)
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x30
