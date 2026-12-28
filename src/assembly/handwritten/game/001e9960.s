/* FUN_001e9960, 164 bytes.
   Kept as assembly: particle kernel with live VU registers or custom register conventions.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_update_opacity
fog_particles_update_opacity:
	addiu $sp, $sp, -0x20
	lui $t7, 0x7000
	sd $ra, 0x10($sp)
	sq $s0, 0x0($sp)
	ori $s0, $t7, 0x3f00
	vaddz.x $vf10, $vf0, $vf25z
	lqc2 $vf8, 0x0($s0)
	lqc2 $vf9, 0x50($s0)
	vsubx.y $vf11, $vf8, $vf28x
	qmfc2 $t7, $vf11
	bgez $t7, .L001e99a4
	 vsub.y $vf11, $vf8, $vf28
	qmfc2 $t7, $vf11
	bgezl $t7, .L001e99a4
	 vsub.x $vf10, $vf10, $vf10
	vmuly.x $vf10, $vf10, $vf11y
	vmuly.x $vf10, $vf10, $vf25y
.L001e99a4:
	vsubz.y $vf11, $vf8, $vf28z
	qmfc2 $t7, $vf11
	bgtzl $t7, .L001e99b4
	 vaddz.x $vf10, $vf0, $vf21z
.L001e99b4:
	qmfc2 $t7, $vf22
	mtc1 $t7, $f12
	dsrl32 $t7, $t7, 0x0
	jal math_vu_random_biased
	 mtc1 $t7, $f13
	mfc1 $t7, $f4
	qmtc2 $t7, $vf11
	vaddx.y $vf9, $vf9, $vf11x
	vsub.x $vf10, $vf9, $vf10
	vmulz.x $vf10, $vf10, $vf22z
	vsubx.y $vf9, $vf9, $vf10x
	vmulw.y $vf9, $vf9, $vf22w
	vaddy.x $vf9, $vf9, $vf9y
	vmax.x $vf9, $vf9, $vf0
	vminiz.x $vf9, $vf9, $vf21z
	sqc2 $vf9, 0x50($s0)
	ld $ra, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x20
