/* FUN_0019afa0, 48 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_random_int
math_random_int:
	lui $t5, %hi(D_00361970)
	addiu $t5, $t5, %lo(D_00361970)
	lui $t6, 0x41c6
	lw $t7, 0x0($t5)
	ori $t6, $t6, 0x4e6d
	mult $t7, $t7, $t6
	addiu $t7, $t7, 0x3039
	dsll32 $t7, $t7, 0x1
	dsrl32 $t7, $t7, 0x1
	sw $t7, 0x0($t5)
	jr $ra
	 addu $v0, $t7, $zero
