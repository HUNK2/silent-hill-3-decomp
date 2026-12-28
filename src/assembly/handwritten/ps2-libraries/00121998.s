/* FUN_00121998, 72 bytes.
   Kept as assembly: handwritten GNU-library kernel with custom register use; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0ClipScreen
sceVu0ClipScreen:
	vsub.xyzw $vf4, $vf0, $vf0
	lui $v0, 0x4580
	dsll $v0, $v0, 0x10
	ori $v0, $v0, 0x4580
	dsll $v0, $v0, 0x10
	lqc2 $vf7, 0x0($a0)
	qmtc2 $v0, $vf6
	ctc2 $zero, $vi16
	vsub.xyw $vf5, $vf7, $vf4
	vsub.xy $vf5, $vf6, $vf7
	vnop
	vnop
	vnop
	vnop
	vnop
	cfc2 $v0, $vi16
	jr $ra
	 andi $v0, $v0, 0xc0
