/* FUN_0023d760, 48 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl effect_vu_load_matrix_pair
effect_vu_load_matrix_pair:
	lqc2 $vf13, 0x0($a0)
	lqc2 $vf14, 0x10($a0)
	lqc2 $vf15, 0x20($a0)
	lqc2 $vf16, 0x30($a0)
	lqc2 $vf17, 0x0($a1)
	lqc2 $vf18, 0x10($a1)
	lqc2 $vf19, 0x20($a1)
	lqc2 $vf20, 0x30($a1)
	vnop
	vnop
	jr $ra
	 vnop
