/* FUN_00121890, 88 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0RotTransPersN
sceVu0RotTransPersN:
	lqc2 $vf4, 0x0($a1)
	lqc2 $vf5, 0x10($a1)
	lqc2 $vf6, 0x20($a1)
	lqc2 $vf7, 0x30($a1)
.L001218a0:
	lqc2 $vf8, 0x0($a2)
	vmulax.xyzw ACC, $vf4, $vf8x
	vmadday.xyzw ACC, $vf5, $vf8y
	vmaddaz.xyzw ACC, $vf6, $vf8z
	vmaddw.xyzw $vf9, $vf7, $vf8w
	vdiv Q, $vf0w, $vf9w
	vwaitq
	vmulq.xyz $vf9, $vf9, Q
	beq $t0, $zero, .L001218cc
	 vftoi4.xyzw $vf10, $vf9
	vftoi0.zw $vf10, $vf9
.L001218cc:
	sqc2 $vf10, 0x0($a0)
	addi $a3, $a3, -0x1
	addi $a2, $a2, 0x10
	bne $zero, $a3, .L001218a0
	 addi $a0, $a0, 0x10
	jr $ra
	 nop
