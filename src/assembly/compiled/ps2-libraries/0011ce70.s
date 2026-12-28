/* FUN_0011ce70, 136 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_make_stream_code
mpeg_make_stream_code:
	daddu $a3, $a1, $zero
	addiu $sp, $sp, -0x10
	daddu $v1, $zero, $zero
	sltiu $v0, $a0, 0xa
	beq $v0, $zero, .L0011ceec
	 daddu $a1, $zero, $zero
	lui $t0, %hi(D_0034cf88)
	sll $a2, $a0, 0x4
	addiu $v0, $t0, %lo(D_0034cf88)
	ori $a0, $zero, 0xffff
	dsll $a0, $a0, 0x18
	addu $v0, $v0, $a2
	ld $v1, 0x8($v0)
	beq $v1, $a0, .L0011cecc
	 sltu $v0, $a0, $v1
	bnel $v0, $zero, .L0011ced8
	 daddu $a1, $zero, $zero
	ori $v0, $zero, 0xff00
	dsll $v0, $v0, 0x18
	beq $v1, $v0, .L0011ced4
	 addiu $v0, $t0, %lo(D_0034cf88)
	b .L0011cee0
	 dsllv $a0, $a3, $a1
.L0011cecc:
	b .L0011ced8
	 addiu $a1, $zero, 0x18
.L0011ced4:
	addiu $a1, $zero, 0x20
.L0011ced8:
	addiu $v0, $t0, %lo(D_0034cf88)
	dsllv $a0, $a3, $a1
.L0011cee0:
	addu $v0, $a2, $v0
	ld $v1, 0x0($v0)
	or $v1, $v1, $a0
.L0011ceec:
	daddu $v0, $v1, $zero
	jr $ra
	 addiu $sp, $sp, 0x10
