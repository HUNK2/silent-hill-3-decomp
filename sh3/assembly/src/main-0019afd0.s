/* FUN_0019afd0, 20 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_0019afd0
FUN_0019afd0:
	por $t4, $zero, $ra
	jal FUN_0019aff0
	 nop
	jr $t4
	 mov.s $f0, $f8
