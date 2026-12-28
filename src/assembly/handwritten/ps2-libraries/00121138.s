/* FUN_00121138, 116 bytes.
   Kept as assembly: handwritten GNU-library kernel with custom register use; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl vu0_compute_sin_cos
vu0_compute_sin_cos:
	lui $t0, %hi(D_0034d120)
	addiu $t0, $t0, %lo(D_0034d120)
	lqc2 $vf5, 0x0($t0)
	vmr32.w $vf6, $vf6
	vaddx.x $vf4, $vf0, $vf6x
	vmul.x $vf6, $vf6, $vf6
	vmulx.yzw $vf4, $vf4, $vf0x
	vmulw.xyzw $vf8, $vf5, $vf6w
	vsub.xyzw $vf5, $vf0, $vf0
	vmulx.xyzw $vf8, $vf8, $vf6x
	vmulx.xyz $vf8, $vf8, $vf6x
	vaddw.x $vf4, $vf4, $vf8w
	vmulx.xy $vf8, $vf8, $vf6x
	vaddz.x $vf4, $vf4, $vf8z
	vmulx.x $vf8, $vf8, $vf6x
	vaddy.x $vf4, $vf4, $vf8y
	vaddx.x $vf4, $vf4, $vf8x
	vaddx.xy $vf4, $vf5, $vf4x
	vmul.x $vf7, $vf4, $vf4
	vsubx.w $vf7, $vf0, $vf7x
	vsqrt Q, $vf7w
	vwaitq
	bne $a3, $zero, .L001211a0
	 vaddq.x $vf7, $vf0, Q
	b .L001211a4
	 vaddx.x $vf4, $vf5, $vf7x
.L001211a0:
	vsubx.x $vf4, $vf5, $vf7x
.L001211a4:
	jr $ra
	 nop
