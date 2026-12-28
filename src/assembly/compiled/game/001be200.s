/* FUN_001be200, 256 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl camera_smooth_rotation
camera_smooth_rotation:
	addiu $sp, $sp, -0x60
	lui $v0, 0x4100
	sd $ra, 0x40($sp)
	mtc1 $v0, $f2
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	lui $v0, 0x4040
	sq $s1, 0x10($sp)
	mtc1 $v0, $f1
	sq $s0, 0x0($sp)
	daddu $s2, $a0, $zero
	lwc1 $f0, 0x0($a3)
	daddu $s1, $a1, $zero
	daddu $s0, $a2, $zero
	mul.s $f0, $f2, $f0
	swc1 $f0, 0x50($sp)
	lwc1 $f0, 0x4($a3)
	lwc1 $f17, 0x50($sp)
	mul.s $f0, $f1, $f0
	swc1 $f0, 0x54($sp)
	lwc1 $f12, 0x0($a1)
	lwc1 $f13, 0x0($a0)
	lwc1 $f14, 0x0($a2)
	lwc1 $f15, 0x0($a3)
	lwc1 $f16, 0x8($a3)
	jal camera_step_angle_velocity
	 daddu $s3, $a3, $zero
	swc1 $f0, 0x0($s1)
	lwc1 $f13, 0x4($s2)
	lwc1 $f14, 0x4($s0)
	lwc1 $f15, 0x4($s3)
	lwc1 $f16, 0xc($s3)
	lwc1 $f17, 0x54($sp)
	jal camera_step_angle_velocity
	 lwc1 $f12, 0x4($s1)
	lui $v0, 0x4020
	swc1 $f0, 0x4($s1)
	ori $v0, $v0, 0xd97c
	mtc1 $v0, $f15
	lwc1 $f14, 0x8($s0)
	lui $v0, 0x4196
	ori $v0, $v0, 0xcbe4
	lwc1 $f12, 0x8($s1)
	lwc1 $f13, 0x8($s2)
	mtc1 $v0, $f17
	jal camera_step_angle_velocity
	 mov.s $f16, $f15
	jal frame_get_seconds
	 swc1 $f0, 0x8($s1)
	lqc2 $vf4, 0x0($s1)
	lqc2 $vf5, 0x0($s2)
	mfc1 $t7, $f0
	nop
	qmtc2 $t7, $vf6
	vmulx.xyzw $vf4, $vf4, $vf6x
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($s2)
	ld $ra, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x60
