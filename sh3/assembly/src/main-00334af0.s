/* FUN_00334af0, 88 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00334af0
FUN_00334af0:
	addiu $sp, $sp, -0x10
	sd $ra, 0x0($sp)
	jal FUN_003349a0
	 lqc2 $vf26, 0x0($a1)
	jal FUN_00334a70
	 nop
	jal FUN_00334960
	 nop
	jal FUN_00334a40
	 nop
	jal FUN_00334970
	 nop
	jal FUN_00334a20
	 nop
	jal FUN_00334970
	 nop
	sqc2 $vf20, 0x0($a0)
	sqc2 $vf21, 0x10($a0)
	sqc2 $vf22, 0x20($a0)
	ld $ra, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x10
