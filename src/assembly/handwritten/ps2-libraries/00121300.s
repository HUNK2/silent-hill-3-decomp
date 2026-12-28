/* FUN_00121300, 168 bytes.
   Kept as assembly: handwritten GNU-library kernel with custom register use; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0RotMatrixY
sceVu0RotMatrixY:
	mtc1 $zero, $f0
	c.lt.s $f12, $f0
	lui $at, 0x3fc9
	ori $at, $at, 0xfdb
	mtc1 $at, $f0
	bc1f .L00121328
	 nop
	add.s $f12, $f0, $f12
	j .L00121330
	 addiu $a3, $zero, 0x1
.L00121328:
	sub.s $f12, $f0, $f12
	daddu $a3, $zero, $zero
.L00121330:
	mfc1 $t0, $f12
	qmtc2 $t0, $vf6
	daddu $a2, $ra, $zero
	jal vu0_compute_sin_cos
	 nop
	daddu $ra, $a2, $zero
	vmove.xyzw $vf6, $vf5
	vmove.xyzw $vf7, $vf5
	vmove.xyzw $vf8, $vf5
	vmove.xyzw $vf9, $vf5
	vaddw.y $vf7, $vf5, $vf0w
	vaddw.w $vf9, $vf5, $vf0w
	vsub.zw $vf4, $vf4, $vf4
	vsubx.z $vf6, $vf5, $vf4x
	vaddy.x $vf6, $vf5, $vf4y
	vaddx.x $vf8, $vf5, $vf4x
	vaddy.z $vf8, $vf5, $vf4y
	addiu $a3, $zero, 0x4
.L00121378:
	lqc2 $vf4, 0x0($a1)
	vmulax.xyzw ACC, $vf6, $vf4x
	vmadday.xyzw ACC, $vf7, $vf4y
	vmaddaz.xyzw ACC, $vf8, $vf4z
	vmaddw.xyzw $vf5, $vf9, $vf4w
	sqc2 $vf5, 0x0($a0)
	addi $a3, $a3, -0x1
	addi $a1, $a1, 0x10
	bne $zero, $a3, .L00121378
	 addi $a0, $a0, 0x10
	jr $ra
	 nop
