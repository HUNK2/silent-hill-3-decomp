/* FUN_0019eee0, 916 bytes.
   Kept as assembly: handwritten collision kernel; VU operations throughout.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl collision_segment_cylinder_test
collision_segment_cylinder_test:
	addiu $v0, $a0, 0x10
	sw $zero, 0x0($a0)
	lqc2 $vf1, 0x0($a1)
	lqc2 $vf2, 0x0($a2)
	lqc2 $vf3, 0x0($a3)
	lqc2 $vf4, 0x10($a3)
	vaddw.xz $vf5, $vf3, $vf4w
	vsubw.xz $vf6, $vf3, $vf4w
	vmax.xyz $vf7, $vf1, $vf2
	vmini.xyz $vf8, $vf1, $vf2
	vadd.y $vf5, $vf0, $vf3
	vadd.y $vf6, $vf0, $vf4
	vnop
	vnop
	ctc2 $zero, $vi16
	vsub.xyz $vf5, $vf5, $vf8
	vsub.xyz $vf6, $vf7, $vf6
	vnop
	vnop
	vnop
	vnop
	vnop
	cfc2 $t0, $vi16
	andi $t0, $t0, 0x80
	bne $t0, $zero, .L0019f26c
	 vnop
	vsub.xz $vf5, $vf1, $vf3
	vsub.xz $vf6, $vf2, $vf3
	vmul.xz $vf7, $vf5, $vf5
	vmul.xz $vf8, $vf6, $vf6
	vsub.xyz $vf9, $vf6, $vf5
	vmul.w $vf10, $vf4, $vf4
	vaddz.x $vf7, $vf7, $vf7z
	vaddz.x $vf8, $vf8, $vf8z
	vmul.xz $vf11, $vf9, $vf9
	vsubw.x $vf12, $vf0, $vf4w
	vsubw.x $vf13, $vf7, $vf10w
	vsqrt Q, $vf7x
	vsubw.x $vf14, $vf8, $vf10w
	vaddz.x $vf11, $vf11, $vf11z
	sub.s $f0, $f0, $f0
	qmfc2 $t0, $vf13
	mtc1 $t0, $f1
	qmfc2 $t0, $vf14
	mtc1 $t0, $f2
	vwaitq
	vaddq.x $vf7, $vf12, Q
	vnop
	c.le.s $f1, $f0
	bc1t .L0019f12c
	 vnop
	vsqrt Q, $vf8x
	vmul.x $vf7, $vf7, $vf7
	qmfc2 $t0, $vf11
	mtc1 $t0, $f1
	qmfc2 $t0, $vf7
	mtc1 $t0, $f3
	vwaitq
	vaddq.x $vf8, $vf12, Q
	vnop
	c.lt.s $f1, $f3
	bc1t .L0019f26c
	 vmul.x $vf8, $vf8, $vf8
	c.le.s $f2, $f1
	bc1t .L0019effc
	 vnop
	qmfc2 $t0, $vf8
	mtc1 $t0, $f2
	c.lt.s $f1, $f2
	bc1t .L0019f26c
	 vnop
.L0019effc:
	qmfc2 $t0, $vf9
	mtc1 $t0, $f1
	c.eq.s $f0, $f1
	bc1t .L0019f0d0
	 vnop
	vnop
	vnop
	vdiv Q, $vf9z, $vf9x
	vwaitq
	vaddq.x $vf7, $vf0, Q
	vaddaz.x ACC, $vf0, $vf5z
	vmsub.x $vf8, $vf7, $vf5
	vaddaw.x ACC, $vf0, $vf0w
	vmadd.x $vf11, $vf7, $vf7
	vadda.x ACC, $vf0, $vf0
	vmsuba.x ACC, $vf8, $vf8
	vmaddw.x $vf12, $vf11, $vf10w
	qmfc2 $t0, $vf12
	mtc1 $t0, $f1
	c.lt.s $f1, $f0
	bc1t .L0019f26c
	 vnop
	vsqrt Q, $vf12x
	vmul.x $vf13, $vf7, $vf8
	vsub.x $vf13, $vf0, $vf13
	vwaitq
	vaddq.x $vf12, $vf0, Q
	vdiv Q, $vf0w, $vf11x
	vwaitq
	vmulq.x $vf11, $vf12, Q
	vmulq.x $vf12, $vf13, Q
	vsub.x $vf13, $vf0, $vf11
	vsub.x $vf14, $vf11, $vf5
	vadd.x $vf10, $vf12, $vf11
	vsub.x $vf11, $vf12, $vf11
	vsub.x $vf13, $vf13, $vf5
	vabs.x $vf14, $vf14
	vmul.x $vf15, $vf10, $vf7
	vmul.x $vf16, $vf11, $vf7
	vabs.x $vf13, $vf13
	qmfc2 $t0, $vf14
	mtc1 $t0, $f1
	vadd.x $vf15, $vf15, $vf8
	vadd.x $vf16, $vf16, $vf8
	qmfc2 $t0, $vf13
	mtc1 $t0, $f2
	c.le.s $f1, $f2
	bc1t .L0019f134
	 vnop
	vadd.x $vf10, $vf0, $vf11
	vadd.x $vf15, $vf0, $vf16
	j .L0019f134
	 vnop
.L0019f0d0:
	vadda.x ACC, $vf10, $vf0
	vmadd.x $vf7, $vf5, $vf5
	vsqrt Q, $vf7x
	vsubz.x $vf11, $vf0, $vf5z
	vsubz.x $vf12, $vf0, $vf5z
	vadd.x $vf10, $vf5, $vf0
	vwaitq
	vaddq.x $vf11, $vf11, Q
	vsubq.x $vf12, $vf12, Q
	vaddq.x $vf15, $vf0, Q
	vabs.x $vf11, $vf11
	vabs.x $vf12, $vf12
	vsub.x $vf16, $vf0, $vf15
	qmfc2 $t0, $vf11
	mtc1 $t0, $f1
	qmfc2 $t0, $vf12
	mtc1 $t0, $f2
	c.le.s $f1, $f2
	bc1t .L0019f134
	 vnop
	vadd.x $vf15, $vf16, $vf0
	j .L0019f134
	 vnop
.L0019f12c:
	vadd.x $vf10, $vf0, $vf5
	vaddz.x $vf15, $vf0, $vf5z
.L0019f134:
	vsub.xyz $vf7, $vf2, $vf1
	qmfc2 $t0, $vf9
	mtc1 $t0, $f1
	c.eq.s $f0, $f1
	bc1f .L0019f170
	 vnop
	vaddz.x $vf8, $vf0, $vf9z
	qmfc2 $t0, $vf8
	mtc1 $t0, $f1
	c.eq.s $f0, $f1
	bc1f .L0019f190
	 vnop
	vaddy.x $vf16, $vf0, $vf1y
	j .L0019f1a8
	 vnop
.L0019f170:
	vdiv Q, $vf0w, $vf9x
	vsub.x $vf8, $vf10, $vf5
	vadday.x ACC, $vf0, $vf1y
	vmuly.x $vf8, $vf8, $vf7y
	vwaitq
	vmaddq.x $vf16, $vf8, Q
	j .L0019f1a8
	 vnop
.L0019f190:
	vdiv Q, $vf0w, $vf9z
	vsubz.x $vf8, $vf15, $vf5z
	vadday.x ACC, $vf0, $vf1y
	vmuly.x $vf8, $vf8, $vf7y
	vwaitq
	vmaddq.x $vf16, $vf8, Q
.L0019f1a8:
	vsub.w $vf10, $vf10, $vf10
	vaddy.x $vf11, $vf0, $vf4y
	vaddy.x $vf12, $vf0, $vf3y
	qmfc2 $t0, $vf16
	mtc1 $t0, $f1
	qmfc2 $t0, $vf11
	mtc1 $t0, $f2
	c.lt.s $f1, $f2
	bc1t .L0019f204
	 qmfc2 $t0, $vf12
	mtc1 $t0, $f2
	c.lt.s $f2, $f1
	bc1t .L0019f1f4
	 vnop
	vaddx.z $vf10, $vf0, $vf15x
	vaddx.y $vf10, $vf0, $vf16x
	vadd.xz $vf10, $vf10, $vf3
	j .L0019f260
	 vnop
.L0019f1f4:
	vsub.y $vf8, $vf3, $vf1
	vadd.y $vf10, $vf3, $vf0
	j .L0019f20c
	 vnop
.L0019f204:
	vsub.y $vf8, $vf4, $vf1
	vadd.y $vf10, $vf4, $vf0
.L0019f20c:
	qmfc2 $t0, $vf7
	mtc1 $t0, $f1
	c.eq.s $f0, $f1
	bc1t .L0019f22c
	 vadd.xz $vf10, $vf0, $vf0
	vdiv Q, $vf8y, $vf7y
	vwaitq
	vmulq.xz $vf10, $vf7, Q
.L0019f22c:
	vadd.xz $vf10, $vf10, $vf1
	vaddw.x $vf12, $vf0, $vf4w
	vsub.xz $vf11, $vf10, $vf3
	vmul.x $vf12, $vf12, $vf12
	vmul.xz $vf11, $vf11, $vf11
	vaddz.x $vf11, $vf11, $vf11z
	qmfc2 $t0, $vf12
	mtc1 $t0, $f1
	qmfc2 $t0, $vf11
	mtc1 $t0, $f2
	c.lt.s $f1, $f2
	bc1t .L0019f26c
	 vnop
.L0019f260:
	addi $t0, $zero, 0x1
	sw $t0, 0x0($a0)
	sqc2 $vf10, 0x0($v0)
.L0019f26c:
	jr $ra
	 lw $v0, 0x0($a0)
