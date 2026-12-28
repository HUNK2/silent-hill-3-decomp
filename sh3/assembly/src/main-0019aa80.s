/* FUN_0019aa80, 24 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_0019aa80
FUN_0019aa80:
	por $t6, $zero, $ra
	jal FUN_0019aad0
	 lqc2 $vf4, 0x0($a0)
	qmfc2 $t7, $vf4
	jr $t6
	 mtc1 $t7, $f0
