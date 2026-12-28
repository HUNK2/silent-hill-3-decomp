/* FUN_00334aa0, 80 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vector_wrap_angles
math_vector_wrap_angles:
	lqc2 $vf26, 0x0($a0)
	addiu $v1, $gp, -0x7f70
	lqc2 $vf10, 0x0($v1)
	vmulx.xyz $vf27, $vf26, $vf10x
	nop
	nop
	nop
	vftoi0.xyzw $vf27, $vf27
	nop
	nop
	qmfc2.i $t0, $vf27
	psllw $t0, $t0, 0x8
	psraw $t0, $t0, 0x8
	qmtc2.i $t0, $vf27
	vitof0.xyzw $vf27, $vf27
	nop
	nop
	vmuly.xyz $vf27, $vf27, $vf10y
	jr $ra
	 sqc2 $vf27, 0x0($a0)
