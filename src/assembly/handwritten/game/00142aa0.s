/* FUN_00142aa0, 104 bytes.
   Kept as assembly: handwritten packet or sort kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl effect_count_clipped_points
effect_count_clipped_points:
	daddu $v0, $zero, $zero
	lqc2 $vf28, 0x0($a0)
	lqc2 $vf29, 0x10($a0)
	lqc2 $vf30, 0x20($a0)
	lqc2 $vf31, 0x30($a0)
	lqc2 $vf4, 0x0($a1)
	nop
.L00142abc:
	vmulax.xyzw ACC, $vf28, $vf4x
	vmadday.xyzw ACC, $vf29, $vf4y
	vmaddaz.xyzw ACC, $vf30, $vf4z
	vmaddw.xyzw $vf4, $vf31, $vf0w
	vclipw.xyz $vf4, $vf4w
	vnop
	vnop
	addi $a2, $a2, -0x1
	addiu $a1, $a1, 0x10
	lqc2 $vf4, 0x0($a1)
	cfc2 $t1, $vi18
	andi $t1, $t1, 0x3f
	beq $zero, $t1, .L00142af8
	 nop
	addiu $v0, $v0, 0x1
.L00142af8:
	bgtz $a2, .L00142abc
	 nop
	jr $ra
	 nop
