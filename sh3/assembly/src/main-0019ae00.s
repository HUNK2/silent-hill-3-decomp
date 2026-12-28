/* FUN_0019ae00, 32 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_0019ae00
FUN_0019ae00:
	por $t5, $zero, $ra
	jal FUN_0019abd0
	 nop
	vaddx.z $vf4, $vf0, $vf4x
	vaddy.x $vf4, $vf0, $vf4y
	vsub.yw $vf4, $vf0, $vf0
	jr $t5
	 sqc2 $vf4, 0x0($a0)
