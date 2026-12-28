/* FUN_00164910, 36 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl event_point_edge_side
event_point_edge_side:
	sub.s $f1, $f12, $f14
	sub.s $f2, $f17, $f15
	sub.s $f3, $f13, $f15
	sub.s $f4, $f16, $f14
	mul.s $f1, $f1, $f2
	mul.s $f3, $f3, $f4
	sub.s $f0, $f1, $f3
	jr $ra
	 nop
