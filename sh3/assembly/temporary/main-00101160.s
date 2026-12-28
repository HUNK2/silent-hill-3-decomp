/* FUN_00101160, 172 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00101160
FUN_00101160:
	addiu $sp, $sp, -0x40
	sd $ra, 0x30($sp)
	sd $s2, 0x20($sp)
	sd $s1, 0x10($sp)
	sd $s0, 0x0($sp)
	mfc0 $s1, $12
	lui $v0, 0x1
	and $s1, $s1, $v0
	beq $s1, $zero, .L001011ac
	 lui $s2, %hi(D_003494fc)
.L00101188:
	di
	sync.p
	mfc0 $v0, $12
	lui $v1, 0x1
	and $v0, $v0, $v1
	bne $v0, $zero, .L00101188
	 nop
	b .L001011b0
	 lw $v0, %lo(D_003494fc)($s2)
.L001011ac:
	lw $v0, %lo(D_003494fc)($s2)
.L001011b0:
	jal FUN_00100a40
	 addu $s0, $v0, $a0
	sltu $v0, $v0, $s0
	beq $v0, $zero, .L001011e8
	 lw $v0, %lo(D_003494fc)($s2)
	jal FUN_0010e928
	 nop
	addiu $v1, $zero, 0xc
	beq $s1, $zero, .L001011dc
	 sw $v1, 0x0($v0)
	ei
.L001011dc:
	lui $v0, 0xffff
	b .L001011f4
	 ori $v0, $v0, 0xffff
.L001011e8:
	beq $s1, $zero, .L001011f4
	 sw $s0, %lo(D_003494fc)($s2)
	ei
.L001011f4:
	ld $ra, 0x30($sp)
	ld $s2, 0x20($sp)
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x40
