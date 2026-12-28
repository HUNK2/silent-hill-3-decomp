/* FUN_0019aaa0, 36 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_atan2_xy
math_atan2_xy:
	mfc1 $t6, $f12
	mfc1 $t7, $f13
	por $t5, $zero, $ra
	pcpyld $t7, $t6, $t7
	jal math_vu_atan2
	 qmtc2 $t7, $vf4
	qmfc2 $t7, $vf4
	jr $t5
	 mtc1 $t7, $f0
