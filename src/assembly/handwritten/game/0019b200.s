/* FUN_0019b200, 56 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vector_bounds
math_vector_bounds:
	addi $t7, $a3, -0x1
	lqc2 $vf5, 0x0($a2)
	blez $t7, .L0019b22c
	 vmove.xyzw $vf6, $vf5
.L0019b210:
	lqc2 $vf4, 0x0($a2)
	vmini.xyzw $vf5, $vf5, $vf4
	vmax.xyzw $vf6, $vf6, $vf4
	addi $t7, $t7, -0x1
	addiu $a2, $a2, 0x10
	bne $t7, $zero, .L0019b210
	 nop
.L0019b22c:
	sqc2 $vf5, 0x0($a0)
	jr $ra
	 sqc2 $vf6, 0x0($a1)
