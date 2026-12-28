/* FUN_0019af00, 48 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_0019af00
FUN_0019af00:
	por $t5, $zero, $ra
	jal FUN_0019abd0
	 vsub.xyzw $vf6, $vf6, $vf6
	vmove.xyzw $vf7, $vf6
	vmr32.xyzw $vf8, $vf0
	vmove.xyzw $vf9, $vf0
	vadd.xy $vf6, $vf0, $vf4
	vsuby.x $vf7, $vf0, $vf4y
	jal FUN_0019af30
	 vaddx.y $vf7, $vf0, $vf4x
	jr $t5
	 nop
