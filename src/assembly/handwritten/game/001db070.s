/* FUN_001db070, 148 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl effect_vu_transform_vertex
effect_vu_transform_vertex:
	lqc2 $vf1, 0x0($a1)
	lqc2 $vf3, 0x10($a1)
	lqc2 $vf4, 0x20($a1)
	lqc2 $vf5, 0x0($a2)
	vmulax.xyzw ACC, $vf13, $vf1x
	vmadday.xyzw ACC, $vf14, $vf1y
	vmaddaz.xyzw ACC, $vf15, $vf1z
	vmaddw.xyzw $vf6, $vf16, $vf0w
	vmulax.xyzw ACC, $vf17, $vf1x
	vmadday.xyzw ACC, $vf18, $vf1y
	vmaddaz.xyzw ACC, $vf19, $vf1z
	vmaddw.xyzw $vf7, $vf20, $vf0w
	vdiv Q, $vf0w, $vf6w
	ori $t1, $zero, 0x3f
	sll $t1, $t1, 0x10
	vclipw.xyz $vf7, $vf7w
	ori $t1, $t1, 0xffff
	vmulax.w ACC, $vf0, $vf5x
	vnop
	vwaitq
	vmaddq.w $vf4, $vf5, Q
	vmulq.xyz $vf3, $vf3, Q
	vmulq.xyzw $vf6, $vf6, Q
	cfc2 $t0, $vi18
	vmaxx.w $vf4, $vf4, $vf0x
	and $t0, $t0, $t1
	vminiy.w $vf6, $vf6, $vf5y
	sqc2 $vf3, 0x0($a0)
	vminiy.w $vf4, $vf4, $vf5y
	daddu $v0, $t0, $zero
	vftoi4.xyzw $vf6, $vf6
	vftoi0.xyzw $vf4, $vf4
	sqc2 $vf6, 0x20($a0)
	sqc2 $vf4, 0x10($a0)
	vnop
	jr $ra
	 vnop
