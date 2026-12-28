/* FUN_00121a40, 140 bytes.
   Kept as assembly: handwritten GNU-library kernel with custom register use; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0ClipAll
sceVu0ClipAll:
	lqc2 $vf8, 0x0($a3)
	lqc2 $vf4, 0x0($a2)
	lqc2 $vf5, 0x10($a2)
	lqc2 $vf6, 0x20($a2)
	lqc2 $vf7, 0x30($a2)
	lqc2 $vf9, 0x0($a0)
	lqc2 $vf10, 0x0($a1)
	lqc2 $vf11, 0x0($a0)
	lqc2 $vf12, 0x0($a1)
.L00121a64:
	vmulax.xyzw ACC, $vf4, $vf8x
	vmadday.xyzw ACC, $vf5, $vf8y
	vmaddaz.xyzw ACC, $vf6, $vf8z
	vmaddw.xyzw $vf8, $vf7, $vf8w
	vmulw.xyz $vf11, $vf9, $vf8w
	vmulw.xyz $vf12, $vf10, $vf8w
	vnop
	vnop
	ctc2 $zero, $vi16
	vsub.xyw $vf11, $vf8, $vf11
	vsub.xyw $vf12, $vf12, $vf8
	vmove.w $vf11, $vf9
	vmove.w $vf12, $vf10
	vnop
	addi $a3, $a3, 0x10
	lqc2 $vf8, 0x0($a3)
	addi $t0, $t0, -0x1
	cfc2 $v0, $vi16
	andi $v0, $v0, 0xc0
	beq $v0, $zero, .L00121ac4
	 nop
	bne $zero, $t0, .L00121a64
	 nop
	addi $v0, $zero, 0x1
.L00121ac4:
	jr $ra
	 nop
