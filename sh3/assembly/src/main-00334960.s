/* FUN_00334960, 16 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00334960
FUN_00334960:
	vmove.xyzw $vf20, $vf16
	vmove.xyzw $vf21, $vf17
	jr $ra
	 vmove.xyzw $vf22, $vf18
