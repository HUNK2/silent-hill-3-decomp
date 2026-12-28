/* FUN_0019aa30, 80 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_wrap_angle
math_wrap_angle:
	addiu $t7, $gp, -0x7fc0
	abs.s $f8, $f12
	lwc1 $f9, 0x14($t7)
	mov.s $f0, $f12
	c.lt.s $f8, $f9
	bc1t .L0019aa78
	 sub.s $f11, $f11, $f11
	add.s $f8, $f8, $f9
	lwc1 $f10, 0x1c($t7)
	mul.s $f8, $f8, $f10
	c.lt.s $f12, $f11
	bc1tl .L0019aa64
	 neg.s $f8, $f8
.L0019aa64:
	cvt.w.s $f8, $f8
	add.s $f9, $f9, $f9
	cvt.s.w $f8, $f8
	mul.s $f8, $f8, $f9
	sub.s $f0, $f0, $f8
.L0019aa78:
	jr $ra
	 nop
