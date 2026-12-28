/* FUN_001aa7e0, 452 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl background_is_cell_in_view
background_is_cell_in_view:
	lqc2 $vf13, 0x0($a0)
	lqc2 $vf14, 0x10($a0)
	lqc2 $vf15, 0x20($a0)
	lqc2 $vf16, 0x30($a0)
	lqc2 $vf1, 0x0($a1)
	lqc2 $vf2, 0x10($a1)
	lqc2 $vf3, 0x20($a1)
	lqc2 $vf4, 0x30($a1)
	lqc2 $vf5, 0x0($a2)
	lqc2 $vf6, 0x10($a2)
	lqc2 $vf7, 0x20($a2)
	vmulax.xyzw ACC, $vf13, $vf1x
	vmadday.xyzw ACC, $vf14, $vf1y
	vmaddaz.xyzw ACC, $vf15, $vf1z
	vmaddw.xyzw $vf9, $vf16, $vf0w
	vmulax.xyzw ACC, $vf13, $vf2x
	vmadday.xyzw ACC, $vf14, $vf2y
	vmaddaz.xyzw ACC, $vf15, $vf2z
	vmaddw.xyzw $vf10, $vf16, $vf0w
	vclipw.xyz $vf9, $vf9w
	vmulax.xyzw ACC, $vf13, $vf3x
	vmadday.xyzw ACC, $vf14, $vf3y
	vmaddaz.xyzw ACC, $vf15, $vf3z
	vmaddw.xyzw $vf11, $vf16, $vf0w
	cfc2 $t0, $vi18
	andi $t0, $t0, 0x3f
	beq $t0, $zero, .L001aa994
	 nop
	vclipw.xyz $vf10, $vf10w
	vmulax.xyzw ACC, $vf13, $vf4x
	vmadday.xyzw ACC, $vf14, $vf4y
	vmaddaz.xyzw ACC, $vf15, $vf4z
	vmaddw.xyzw $vf12, $vf16, $vf0w
	cfc2 $t0, $vi18
	andi $t0, $t0, 0x3f
	beq $t0, $zero, .L001aa994
	 nop
	vclipw.xyz $vf11, $vf11w
	vmove.xyzw $vf20, $vf5
	vmove.xyzw $vf22, $vf1
	vmove.xyzw $vf21, $vf6
	cfc2 $t0, $vi18
	vclipw.xyz $vf12, $vf12w
	andi $t0, $t0, 0x3f
	beq $t0, $zero, .L001aa994
	 nop
	vmove.xyzw $vf23, $vf2
	cfc2 $t0, $vi18
	andi $t0, $t0, 0x3f
	beq $t0, $zero, .L001aa994
	 nop
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf21, $vf7
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf20, $vf6
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf20, $vf5
	vmove.xyzw $vf21, $vf6
	vmove.xyzw $vf23, $vf3
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf21, $vf7
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf20, $vf6
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf20, $vf5
	vmove.xyzw $vf22, $vf4
	vmove.xyzw $vf21, $vf6
	vmove.xyzw $vf23, $vf2
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf21, $vf7
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf20, $vf6
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf20, $vf5
	vmove.xyzw $vf21, $vf6
	vmove.xyzw $vf23, $vf3
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf21, $vf7
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vmove.xyzw $vf20, $vf6
	vcallms 0x0
	cfc2.i $t1, $vi9
	bne $t1, $zero, .L001aa998
	 vnop
	and $t1, $t1, $zero
	b .L001aa998
	 vnop
.L001aa994:
	ori $t1, $zero, 0xf
.L001aa998:
	or $v0, $t1, $t1
	jr $ra
	 nop
