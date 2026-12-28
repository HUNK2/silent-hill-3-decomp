/* FUN_0019abd0, 228 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vu_cos_sin
math_vu_cos_sin:
	addiu $t7, $gp, -0x7fc0
	lwc1 $f10, 0x10($t7)
	abs.s $f9, $f12
	neg.s $f11, $f10
	sub.s $f8, $f10, $f9
	c.lt.s $f8, $f11
	bc1f .L0019ac1c
	 lwc1 $f10, 0x1c($t7)
	mul.s $f9, $f9, $f10
	lwc1 $f10, 0x14($t7)
	cvt.w.s $f9, $f9
	add.s $f13, $f10, $f10
	cvt.s.w $f9, $f9
	mul.s $f9, $f9, $f13
	neg.s $f10, $f10
	add.s $f8, $f8, $f9
	c.lt.s $f8, $f11
	bc1tl .L0019ac1c
	 sub.s $f8, $f10, $f8
.L0019ac1c:
	mul.s $f9, $f8, $f8
	sub.s $f11, $f11, $f11
	lwc1 $f13, 0xc($t7)
	mul.s $f10, $f8, $f9
	adda.s $f11, $f8
	mul.s $f11, $f10, $f9
	madda.s $f13, $f10
	lwc1 $f14, 0x8($t7)
	mul.s $f10, $f11, $f9
	madda.s $f14, $f11
	lwc1 $f13, 0x4($t7)
	lwc1 $f14, 0x0($t7)
	mul.s $f11, $f10, $f9
	madda.s $f13, $f10
	madd.s $f8, $f14, $f11
	lui $t6, 0x3f80
	mul.s $f9, $f8, $f8
	mtc1 $t6, $f10
	mfc1 $t6, $f8
	sub.s $f9, $f10, $f9
	qmtc2 $t6, $vf4
	sqrt.s $f9, $f9
	lwc1 $f10, 0x18($t7)
	mfc1 $t6, $f9
	mul.s $f9, $f12, $f10
	qmtc2 $t6, $vf5
	cvt.w.s $f9, $f9
	sub.s $f10, $f10, $f10
	mfc1 $t6, $f9
	c.lt.s $f12, $f10
	andi $t6, $t6, 0x1
	bc1tl .L0019aca0
	 xori $t6, $t6, 0x1
.L0019aca0:
	beql $t6, $zero, .L0019acac
	 vaddx.y $vf4, $vf0, $vf5x
	vsubx.y $vf4, $vf0, $vf5x
.L0019acac:
	jr $ra
	 vsub.zw $vf4, $vf4, $vf4
