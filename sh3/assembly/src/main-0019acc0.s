/* FUN_0019acc0, 172 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_0019acc0
FUN_0019acc0:
	addiu $t7, $gp, -0x7fc0
	abs.s $f0, $f12
	lwc1 $f10, 0x10($t7)
	c.lt.s $f0, $f10
	bc1t .L0019ad18
	 lwc1 $f9, 0x14($t7)
	add.s $f8, $f0, $f9
	lwc1 $f13, 0x1c($t7)
	mul.s $f8, $f8, $f13
	add.s $f11, $f9, $f9
	cvt.w.s $f8, $f8
	cvt.s.w $f8, $f8
	mul.s $f8, $f8, $f11
	sub.s $f0, $f0, $f8
	c.lt.s $f0, $f10
	bc1fl .L0019ad18
	 sub.s $f0, $f9, $f0
	neg.s $f10, $f10
	neg.s $f9, $f9
	c.lt.s $f0, $f10
	bc1tl .L0019ad18
	 sub.s $f0, $f9, $f0
.L0019ad18:
	mul.s $f8, $f0, $f0
	sub.s $f10, $f10, $f10
	lwc1 $f11, 0xc($t7)
	mul.s $f9, $f0, $f8
	adda.s $f10, $f0
	mul.s $f10, $f9, $f8
	madda.s $f11, $f9
	lwc1 $f13, 0x8($t7)
	mul.s $f9, $f10, $f8
	madda.s $f13, $f10
	lwc1 $f11, 0x4($t7)
	lwc1 $f13, 0x0($t7)
	mul.s $f10, $f9, $f8
	madda.s $f11, $f9
	sub.s $f8, $f8, $f8
	madd.s $f0, $f13, $f10
	c.lt.s $f12, $f8
	bc1tl .L0019ad64
	 neg.s $f0, $f0
.L0019ad64:
	jr $ra
	 nop
