/* FUN_001211b0, 164 bytes.
   Kept as assembly: handwritten GNU-library kernel with custom register use; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0RotMatrixZ
sceVu0RotMatrixZ:
	mtc1 $zero, $f0
	c.lt.s $f12, $f0
	lui $at, 0x3fc9
	ori $at, $at, 0xfdb
	mtc1 $at, $f0
	bc1f .L001211d8
	 nop
	add.s $f12, $f0, $f12
	j .L001211e0
	 addiu $a3, $zero, 0x1
.L001211d8:
	sub.s $f12, $f0, $f12
	daddu $a3, $zero, $zero
.L001211e0:
	mfc1 $t0, $f12
	qmtc2 $t0, $vf6
	daddu $a2, $ra, $zero
	jal vu0_compute_sin_cos
	 nop
	daddu $ra, $a2, $zero
	vmove.xyzw $vf6, $vf5
	vmove.xyzw $vf7, $vf5
	vmove.xyzw $vf9, $vf0
	vsub.xyz $vf9, $vf9, $vf9
	vmr32.xyzw $vf8, $vf9
	vsub.zw $vf4, $vf4, $vf4
	vaddx.y $vf6, $vf5, $vf4x
	vaddy.x $vf6, $vf5, $vf4y
	vsubx.x $vf7, $vf5, $vf4x
	vaddy.y $vf7, $vf5, $vf4y
	addiu $a3, $zero, 0x4
.L00121224:
	lqc2 $vf4, 0x0($a1)
	vmulax.xyzw ACC, $vf6, $vf4x
	vmadday.xyzw ACC, $vf7, $vf4y
	vmaddaz.xyzw ACC, $vf8, $vf4z
	vmaddw.xyzw $vf5, $vf9, $vf4w
	sqc2 $vf5, 0x0($a0)
	addi $a3, $a3, -0x1
	addi $a1, $a1, 0x10
	bne $zero, $a3, .L00121224
	 addi $a0, $a0, 0x10
	jr $ra
	 nop
