/* FUN_001219e0, 96 bytes.
   Kept as assembly: handwritten GNU-library kernel with custom register use; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0ClipScreen3
sceVu0ClipScreen3:
	vsub.xyzw $vf4, $vf0, $vf0
	lui $v0, 0x4580
	dsll $v0, $v0, 0x10
	ori $v0, $v0, 0x4580
	dsll $v0, $v0, 0x10
	lqc2 $vf6, 0x0($a0)
	lqc2 $vf8, 0x0($a1)
	lqc2 $vf9, 0x0($a2)
	qmtc2 $v0, $vf7
	ctc2 $zero, $vi16
	vsub.xyw $vf5, $vf6, $vf4
	vsub.xy $vf5, $vf7, $vf6
	vsub.xyw $vf5, $vf8, $vf4
	vsub.xy $vf5, $vf7, $vf8
	vsub.xyw $vf5, $vf9, $vf4
	vsub.xy $vf5, $vf7, $vf9
	vnop
	vnop
	vnop
	vnop
	vnop
	cfc2 $v0, $vi16
	jr $ra
	 andi $v0, $v0, 0xc0
