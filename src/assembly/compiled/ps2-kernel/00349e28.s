/* FUN_00349e28, 192 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_osd_load_rom_config
kernel_osd_load_rom_config:
	lui $a2, 0xbc00
	lw $a2, 0x3c0($a2)
	beq $a2, $zero, .L00349e78
	 lui $t0, 0x8007
	lui $v0, 0xbc00
	addu $a2, $a2, $v0
	addiu $a3, $t0, 0x4700
	addiu $a2, $a2, 0xf
	daddu $a1, $zero, $zero
	nop
.L00349e50:
	addu $v0, $a2, $a1
	addu $a0, $a3, $a1
	lbu $v1, 0x0($v0)
	addiu $a1, $a1, 0x1
	slti $v0, $a1, 0x26
	sb $v1, 0x0($a0)
	bne $v0, $zero, .L00349e50
	 nop
	b .L00349e7c
	 ld $v1, 0x4700($t0)
.L00349e78:
	ld $v1, 0x4700($t0)
.L00349e7c:
	dsll $v0, $v1, 0x1a
	dsra32 $v0, $v0, 0x0
	andi $v0, $v0, 0x7
	bne $v0, $zero, .L00349ee0
	 nop
	addiu $v0, $zero, -0x101
	dsll $v0, $v0, 0x10
	ori $v0, $v0, 0xffff
	dsll $v0, $v0, 0x10
	ori $v0, $v0, 0xffff
	addiu $a0, $zero, -0xc01
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0xffff
	dsll $a0, $a0, 0x10
	ori $a0, $a0, 0xffff
	and $v0, $v1, $v0
	lui $v1, 0xffff
	ori $v1, $v1, 0xfff
	dsll $v1, $v1, 0x10
	ori $v1, $v1, 0xffff
	dsll $v1, $v1, 0x10
	ori $v1, $v1, 0xffff
	and $v0, $v0, $a0
	and $v0, $v0, $v1
	sd $v0, 0x4700($t0)
.L00349ee0:
	jr $ra
	 nop
