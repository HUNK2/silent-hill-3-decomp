/* FUN_00165f50, 136 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl event_ray_crosses_edge
event_ray_crosses_edge:
	daddu $v0, $zero, $zero
	sub.s $f0, $f0, $f0
	sub.s $f12, $f12, $f18
	sub.s $f13, $f13, $f19
	sub.s $f14, $f14, $f18
	sub.s $f15, $f15, $f19
	mul.s $f1, $f12, $f17
	mul.s $f2, $f13, $f16
	mul.s $f3, $f14, $f17
	mul.s $f4, $f15, $f16
	sub.s $f1, $f1, $f2
	sub.s $f5, $f15, $f13
	sub.s $f3, $f3, $f4
	sub.s $f6, $f14, $f12
	c.le.s $f1, $f0
	bc1t .L00165fd0
	 c.le.s $f0, $f3
	bc1t .L00165fd0
	 mul.s $f1, $f12, $f5
	mul.s $f2, $f13, $f6
	sub.s $f3, $f16, $f12
	sub.s $f4, $f17, $f13
	sub.s $f1, $f1, $f2
	mul.s $f3, $f3, $f5
	mul.s $f4, $f4, $f6
	c.le.s $f1, $f0
	bc1t .L00165fd0
	 sub.s $f3, $f3, $f4
	c.le.s $f3, $f0
	bc1t .L00165fd0
	 nop
	addi $v0, $v0, 0x1
.L00165fd0:
	jr $ra
	 nop
