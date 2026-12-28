/* FUN_001204b0, 80 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVif1PkAddUpkData128
sceVif1PkAddUpkData128:
	addiu $sp, $sp, -0x10
	lw $v0, 0x0($a0)
	sq $a1, 0x0($sp)
	ld $a1, 0x8($sp)
	ld $v1, 0x0($sp)
	dsra32 $a3, $a1, 0x0
	dsll32 $a2, $v1, 0x0
	dsra32 $a2, $a2, 0x0
	dsll32 $a1, $a1, 0x0
	dsra32 $a1, $a1, 0x0
	sw $a2, 0x0($v0)
	dsra32 $v1, $v1, 0x0
	addiu $v0, $v0, 0x4
	addiu $a2, $v0, 0xc
	sw $v1, 0x0($v0)
	sw $a2, 0x0($a0)
	sw $a1, 0x4($v0)
	sw $a3, 0x8($v0)
	jr $ra
	 addiu $sp, $sp, 0x10
