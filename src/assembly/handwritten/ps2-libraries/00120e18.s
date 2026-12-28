/* FUN_00120e18, 68 bytes.
   Kept as assembly: handwritten GNU-library kernel with custom register use; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0MulMatrix
sceVu0MulMatrix:
	lqc2 $vf4, 0x0($a1)
	lqc2 $vf5, 0x10($a1)
	lqc2 $vf6, 0x20($a1)
	lqc2 $vf7, 0x30($a1)
	addiu $a3, $zero, 0x4
.L00120e2c:
	lqc2 $vf8, 0x0($a2)
	vmulax.xyzw ACC, $vf4, $vf8x
	vmadday.xyzw ACC, $vf5, $vf8y
	vmaddaz.xyzw ACC, $vf6, $vf8z
	vmaddw.xyzw $vf9, $vf7, $vf8w
	sqc2 $vf9, 0x0($a0)
	addi $a3, $a3, -0x1
	addi $a2, $a2, 0x10
	bne $zero, $a3, .L00120e2c
	 addi $a0, $a0, 0x10
	jr $ra
	 nop
