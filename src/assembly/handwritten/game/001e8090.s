/* FUN_001e8090, 256 bytes.
   Kept as assembly: particle kernel with live VU registers or custom register conventions.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_spawn_particle
fog_particles_spawn_particle:
	addiu $sp, $sp, -0x60
	lui $at, %hi(fog_particles_y_shift)
	sd $ra, 0x50($sp)
	sq $s4, 0x40($sp)
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	lui $s2, %hi(fog_particles_center_position)
	sq $s0, 0x0($sp)
	lui $s1, %hi(fog_particles_respawn_constants)
	lb $s3, %lo(fog_particles_y_shift)($at)
	daddu $s0, $a0, $zero
	addiu $s1, $s1, %lo(fog_particles_respawn_constants)
	addiu $s2, $s2, %lo(fog_particles_center_position)
	lui $at, %hi(D_01f1a1ee)
	lh $s4, %lo(D_01f1a1ee)($at)
	nop
	lui $t7, 0x3f00
	lqc2 $vf10, 0x0($s1)
	qmtc2 $t7, $vf11
	lqc2 $vf9, 0x0($s2)
	jal math_vu_random_vector
	 vmove.w $vf6, $vf0
	jal math_vu_random_vector
	 vadd.xyz $vf6, $vf4, $vf4
	jal math_vu_random_vector
	 vadd.xyz $vf7, $vf4, $vf4
	vsubw.xyz $vf6, $vf6, $vf0w
	vsubw.xyz $vf7, $vf7, $vf0w
	vsubx.xyz $vf8, $vf4, $vf11x
	vmulx.xyz $vf6, $vf6, $vf10x
	vmulz.xyz $vf7, $vf7, $vf10z
	vadd.xyz $vf6, $vf6, $vf9
	vsub.w $vf7, $vf7, $vf7
	beq $s3, $zero, .L001e812c
	 vsub.w $vf8, $vf8, $vf8
	vabs.y $vf6, $vf6
	vsub.y $vf6, $vf0, $vf6
	vmulw.y $vf6, $vf6, $vf10w
.L001e812c:
	sqc2 $vf6, 0x0($s0)
	sqc2 $vf7, 0x10($s0)
	sqc2 $vf8, 0x20($s0)
	vsub.xyzw $vf6, $vf6, $vf6
	jal math_vu_random_vector
	 vsub.w $vf7, $vf7, $vf7
	jal math_vu_random_vector
	 vadd.x $vf7, $vf0, $vf4
	qmtc2 $s4, $vf8
	vaddx.y $vf7, $vf0, $vf4x
	vitof0.x $vf8, $vf8
	vsubw.z $vf6, $vf6, $vf0w
	vaddz.x $vf7, $vf0, $vf8z
	vsub.yzw $vf8, $vf8, $vf8
	sqc2 $vf6, 0x30($s0)
	sqc2 $vf7, 0x40($s0)
	sqc2 $vf8, 0x50($s0)
	ld $ra, 0x50($sp)
	lq $s4, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x60
