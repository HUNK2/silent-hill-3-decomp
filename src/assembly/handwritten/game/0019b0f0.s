/* FUN_0019b0f0, 20 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_random_biased
math_random_biased:
	por $t4, $zero, $ra
	jal math_vu_random_biased
	 nop
	jr $t4
	 mov.s $f0, $f4
