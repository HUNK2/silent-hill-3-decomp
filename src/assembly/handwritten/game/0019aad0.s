/* FUN_0019aad0, 248 bytes.
   Kept as assembly: trapping or custom-register math kernel without a compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vu_atan2
math_vu_atan2:
	addiu $sp, $sp, -0x30
	sq $t0, 0x0($sp)
	qmfc2 $t0, $vf4
	vabs.xz $vf4, $vf4
	sq $t1, 0x10($sp)
	vsubz.x $vf5, $vf4, $vf4z
	sq $t2, 0x20($sp)
	vsub.y $vf4, $vf4, $vf4
	qmfc2 $t1, $vf5
	sll $t1, $t1, 0x0
	bgez $t1, .L0019ab10
	 xor $t2, $t2, $t2
	vmove.x $vf5, $vf4
	vaddz.x $vf4, $vf0, $vf4z
	ori $t2, $t2, 0x1
	vaddx.z $vf4, $vf0, $vf5x
.L0019ab10:
	qmfc2 $t1, $vf4
	beql $t1, $zero, .L0019abb4
	 vsub.x $vf4, $vf4, $vf4
	addiu $t1, $gp, -0x7ff0
	vdiv Q, $vf4z, $vf4x
	lqc2 $vf5, 0x0($t1)
	lqc2 $vf6, 0x20($t1)
	vwaitq
	vaddq.x $vf8, $vf0, Q
	vmul.x $vf9, $vf8, $vf8
	vmulx.xyzw $vf10, $vf5, $vf9x
	vmulax.x ACC, $vf8, $vf6x
	vmulx.yzw $vf11, $vf10, $vf9x
	vmaddax.x ACC, $vf8, $vf10x
	vmulx.zw $vf10, $vf11, $vf9x
	vmadday.x ACC, $vf8, $vf11y
	vmulx.w $vf11, $vf10, $vf9x
	vmaddaz.x ACC, $vf8, $vf10z
	vmaddw.x $vf8, $vf8, $vf11w
	lqc2 $vf5, 0x10($t1)
	vaddax.x ACC, $vf0, $vf6x
	vmulx.yzw $vf11, $vf5, $vf9x
	vmaddax.x ACC, $vf9, $vf5x
	vmulx.zw $vf10, $vf11, $vf9x
	vmadday.x ACC, $vf9, $vf11y
	vmulx.w $vf11, $vf10, $vf9x
	vmaddaz.x ACC, $vf9, $vf10z
	vmaddw.x $vf9, $vf9, $vf11w
	vdiv Q, $vf8x, $vf9x
	pexcw $t1, $t0
	vaddy.x $vf5, $vf0, $vf6y
	vaddz.x $vf6, $vf0, $vf6z
	vwaitq
	vaddq.x $vf4, $vf0, Q
	beql $t2, $zero, .L0019aba0
	 vsub.x $vf4, $vf5, $vf4
.L0019aba0:
	sll $t2, $t0, 0x0
	bltzl $t1, .L0019abac
	 vsub.x $vf4, $vf6, $vf4
.L0019abac:
	bltzl $t2, .L0019abb4
	 vsub.x $vf4, $vf0, $vf4
.L0019abb4:
	lq $t0, 0x0($sp)
	lq $t1, 0x10($sp)
	lq $t2, 0x20($sp)
	jr $ra
	 addiu $sp, $sp, 0x30
