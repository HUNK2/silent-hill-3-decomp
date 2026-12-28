/* FUN_0019afd0, 20 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_random_float
math_random_float:
	por $t4, $zero, $ra
	jal math_random_float_kernel
	 nop
	jr $t4
	 mov.s $f0, $f8
