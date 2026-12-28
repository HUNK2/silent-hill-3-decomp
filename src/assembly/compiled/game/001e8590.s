/* FUN_001e8590, 1688 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_update
fog_particles_update:
	addiu $sp, $sp, -0x60
	lui $v0, 0x7000
	sd $ra, 0x50($sp)
	sq $s4, 0x40($sp)
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	ori $s2, $v0, 0x3f00
	jal fog_particles_update_center
	 sq $s0, 0x0($sp)
	jal fog_particles_update_stage
	 nop
	lui $at, %hi(fog_particles_particle_count)
	lh $v1, %lo(fog_particles_particle_count)($at)
	blez $v1, .L001e8c08
	 nop
	jal frame_get_seconds
	 nop
	lui $v0, 0x4270
	mtc1 $v0, $f1
	jal fog_particles_set_time_step
	 mul.s $f12, $f1, $f0
	lui $at, %hi(fog_particles_flags)
	lhu $v1, %lo(fog_particles_flags)($at)
	andi $v1, $v1, 0x400
	bne $v1, $zero, .L001e8c08
	 lui $v1, %hi(fog_particles_focus_position)
	lui $v0, %hi(fog_particles_state)
	addiu $v1, $v1, %lo(fog_particles_focus_position)
	addiu $v0, $v0, %lo(fog_particles_state)
	lwc1 $f1, 0x0($v1)
	lwc1 $f8, 0x0($v0)
	lwc1 $f9, 0x8($v1)
	lwc1 $f10, 0x8($v0)
	sub.s $f1, $f1, $f8
	sub.s $f9, $f9, $f10
	mula.s $f1, $f1
	madd.s $f1, $f9, $f9
	lui $v0, 0x46ea
	sqrt.s $f1, $f1
	ori $v0, $v0, 0x6000
	mtc1 $v0, $f0
	nop
	nop
	c.le.s $f1, $f0
	nop
	bc1t .L001e8658
	 nop
	jal fog_particles_reset
	 nop
.L001e8658:
	lui $v0, %hi(fog_particles_update_constants)
	lui $v1, %hi(D_01f1a1a0)
	lui $a0, %hi(fog_particles_center_position)
	addiu $v0, $v0, %lo(fog_particles_update_constants)
	addiu $v1, $v1, %lo(D_01f1a1a0)
	addiu $a0, $a0, %lo(fog_particles_center_position)
	lqc2 $vf20, 0x0($v0)
	lqc2 $vf21, 0x10($v0)
	lqc2 $vf22, 0x20($v0)
	lqc2 $vf23, 0x30($v0)
	lqc2 $vf24, 0x40($v0)
	lqc2 $vf25, 0x50($v0)
	lqc2 $vf26, 0x60($v0)
	lqc2 $vf28, 0x0($v1)
	lqc2 $vf29, 0x0($a0)
	lui $a1, %hi(D_01f15210)
	addiu $a1, $a1, %lo(D_01f15210)
	lui $a0, %hi(fog_particles_cell_density)
	jal SyncDCache
	 addiu $a0, $a0, %lo(fog_particles_cell_density)
	lui $a2, %hi(fog_particles_cell_density)
	addiu $a0, $zero, 0x80
	daddu $a1, $zero, $zero
	jal scratchpad_dma_start_to
	 addiu $a2, $a2, %lo(fog_particles_cell_density)
	lui $v0, 0x7000
	ori $t0, $v0, 0x800
	addi $t1, $zero, 0x20
.L001e86c8:
	addiu $t1, $t1, -0x1
	sq $zero, 0x0($t0)
	sq $zero, 0x10($t0)
	sq $zero, 0x20($t0)
	sq $zero, 0x30($t0)
	bne $t1, $zero, .L001e86c8
	 addiu $t0, $t0, 0x40
	lui $at, %hi(D_01f1a19c)
	lwc1 $f1, %lo(D_01f1a19c)($at)
	mtc1 $zero, $f0
	nop
	c.eq.s $f1, $f0
	nop
	bc1t .L001e870c
	 nop
	jal fog_particles_apply_draft
	 nop
.L001e870c:
	lui $at, %hi(fog_particles_wall_count)
	lh $v0, %lo(fog_particles_wall_count)($at)
	blez $v0, .L001e874c
	 nop
	lui $a0, %hi(D_01f15210)
	sll $v0, $v0, 0x6
	addiu $a0, $a0, %lo(D_01f15210)
	jal SyncDCache
	 addu $a1, $a0, $v0
	lui $at, %hi(fog_particles_wall_count)
	lui $a2, %hi(D_01f15210)
	lh $v0, %lo(fog_particles_wall_count)($at)
	addiu $a1, $zero, 0x1000
	addiu $a2, $a2, %lo(D_01f15210)
	jal scratchpad_dma_start_to
	 sll $a0, $v0, 0x2
.L001e874c:
	lui $at, %hi(fog_particles_wall_count)
	lui $s3, %hi(fog_particles_state)
	lh $s1, %lo(fog_particles_wall_count)($at)
	daddu $a0, $zero, $zero
	jal scratchpad_dma_wait_to
	 addiu $s3, $s3, %lo(fog_particles_state)
	lui $at, %hi(fog_particles_particle_count)
	b .L001e8968
	 lh $s0, %lo(fog_particles_particle_count)($at)
.L001e8770:
	lq $t5, 0x0($s3)
	lq $t6, 0x10($s3)
	lq $t7, 0x20($s3)
	sq $t5, 0x0($s2)
	sq $t6, 0x10($s2)
	sq $t7, 0x20($s2)
	lq $t5, 0x30($s3)
	lq $t6, 0x40($s3)
	lq $t7, 0x50($s3)
	sq $t5, 0x30($s2)
	sq $t6, 0x40($s2)
	sq $t7, 0x50($s2)
	lui $v0, 0xccbe
	ori $v0, $v0, 0xbc20
	lwc1 $f0, 0x0($s2)
	mtc1 $v0, $f2
	nop
	c.lt.s $f0, $f2
	nop
	bc1t .L001e8828
	 lui $v0, 0x4cbe
	ori $v0, $v0, 0xbc20
	mtc1 $v0, $f1
	nop
	c.le.s $f0, $f1
	nop
	bc1f .L001e8828
	 nop
	lwc1 $f0, 0x4($s2)
	c.lt.s $f0, $f2
	nop
	bc1t .L001e8828
	 nop
	c.le.s $f0, $f1
	nop
	bc1f .L001e8828
	 nop
	lwc1 $f0, 0x8($s2)
	c.lt.s $f0, $f2
	nop
	bc1t .L001e8828
	 nop
	c.le.s $f0, $f1
	nop
	bc1t .L001e8830
	 nop
.L001e8828:
	jal fog_particles_respawn_particle
	 nop
.L001e8830:
	lw $v0, 0x5c($s2)
	beq $v0, $zero, .L001e8878
	 nop
	lwc1 $f1, 0x50($s2)
	lui $v0, 0x3f40
	mtc1 $v0, $f2
	lui $v0, 0x3f80
	mtc1 $v0, $f0
	nop
	mul.s $f1, $f1, $f2
	c.le.s $f1, $f0
	nop
	bc1f .L001e8888
	 swc1 $f1, 0x50($s2)
	jal fog_particles_respawn_particle
	 nop
	b .L001e8888
	 nop
.L001e8878:
	lw $v0, 0x58($s2)
	blez $v0, .L001e8888
	 addiu $v0, $zero, 0x1
	sw $v0, 0x5c($s2)
.L001e8888:
	beq $s1, $zero, .L001e88a0
	 nop
	jal fog_particles_collide_walls
	 nop
	b .L001e88dc
	 nop
.L001e88a0:
	lui $at, %hi(D_01f1a1ac)
	lw $t7, %lo(D_01f1a1ac)($at)
	lui $v0, 0x7000
	ori $v1, $v0, 0x3ff0
	addiu $v0, $s2, 0x10
	nop
	lqc2 $vf4, 0x0($v0)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($v1)
	lqc2 $vf4, 0x0($s2)
	lqc2 $vf5, 0x0($v1)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($s2)
	sw $zero, 0x58($s2)
.L001e88dc:
	nop
	lui $v0, %hi(fog_particles_wind_velocity)
	addiu $v1, $s2, 0x10
	addiu $v0, $v0, %lo(fog_particles_wind_velocity)
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($v0)
	vadd.xyz $vf4, $vf4, $vf5
	jal fog_particles_apply_density
	 sqc2 $vf4, 0x0($v1)
	jal fog_particles_update_opacity
	 nop
	lwc1 $f1, 0x14($s2)
	lui $v0, 0xc000
	mtc1 $v0, $f0
	nop
	c.lt.s $f1, $f0
	nop
	bc1f .L001e892c
	 addiu $v0, $zero, 0x1
	sw $v0, 0x5c($s2)
.L001e892c:
	nop
	lq $t5, 0x0($s2)
	lq $t6, 0x10($s2)
	lq $t7, 0x20($s2)
	sq $t5, 0x0($s3)
	sq $t6, 0x10($s3)
	sq $t7, 0x20($s3)
	lq $t5, 0x30($s2)
	lq $t6, 0x40($s2)
	lq $t7, 0x50($s2)
	sq $t5, 0x30($s3)
	sq $t6, 0x40($s3)
	sq $t7, 0x50($s3)
	addiu $s0, $s0, -0x1
	addiu $s3, $s3, 0x60
.L001e8968:
	bgtz $s0, .L001e8770
	 lui $a0, %hi(fog_particles_cell_density)
	lui $a1, %hi(D_01f15210)
	addiu $a0, $a0, %lo(fog_particles_cell_density)
	jal InvalidDCache
	 addiu $a1, $a1, %lo(D_01f15210)
	lui $a2, %hi(fog_particles_cell_density)
	addiu $a0, $zero, 0x80
	addiu $a1, $zero, 0x800
	jal scratchpad_dma_start_from
	 addiu $a2, $a2, %lo(fog_particles_cell_density)
	lui $v0, 0x7000
	daddu $a0, $zero, $zero
	ori $a1, $v0, 0x3ff0
	ori $v1, $v0, 0x800
	lui $v0, 0x7f7f
	ori $v0, $v0, 0xffff
	mtc1 $v0, $f1
	b .L001e89dc
	 daddu $s0, $zero, $zero
.L001e89b8:
	lwc1 $f0, 0x0($v1)
	c.lt.s $f0, $f1
	nop
	bc1f .L001e89d4
	 addiu $v1, $v1, 0x4
	mov.s $f1, $f0
	daddu $a0, $s0, $zero
.L001e89d4:
	nop
	addiu $s0, $s0, 0x1
.L001e89dc:
	nop
	slti $v0, $s0, 0x200
	bne $v0, $zero, .L001e89b8
	 nop
	sra $s0, $a0, 0x6
	slti $v0, $s0, 0x4
	bne $v0, $zero, .L001e8a00
	 lui $at, %hi(fog_particles_range)
	addiu $s0, $s0, -0x8
.L001e8a00:
	lui $v0, 0x4080
	lwc1 $f0, %lo(fog_particles_range)($at)
	mtc1 $v0, $f1
	mtc1 $s0, $f2
	sra $v0, $a0, 0x3
	andi $s0, $v0, 0x7
	cvt.s.w $f2, $f2
	slti $v0, $s0, 0x4
	div.s $f0, $f0, $f1
	nop
	mul.s $f0, $f2, $f0
	bne $v0, $zero, .L001e8a38
	 swc1 $f0, 0x0($a1)
	addiu $s0, $s0, -0x8
.L001e8a38:
	lui $at, %hi(fog_particles_range)
	lui $v0, 0x4080
	lwc1 $f0, %lo(fog_particles_range)($at)
	mtc1 $s0, $f2
	mtc1 $v0, $f1
	andi $s0, $a0, 0x7
	cvt.s.w $f2, $f2
	slti $v0, $s0, 0x4
	div.s $f0, $f0, $f1
	nop
	mul.s $f0, $f2, $f0
	bne $v0, $zero, .L001e8a70
	 swc1 $f0, 0x4($a1)
	addiu $s0, $s0, -0x8
.L001e8a70:
	lui $at, %hi(fog_particles_range)
	lui $v0, 0x4080
	lwc1 $f0, %lo(fog_particles_range)($at)
	lui $v1, %hi(D_01f1a180)
	mtc1 $v0, $f1
	addiu $v1, $v1, %lo(D_01f1a180)
	mtc1 $s0, $f2
	lui $v0, %hi(fog_particles_center_position)
	cvt.s.w $f2, $f2
	addiu $v0, $v0, %lo(fog_particles_center_position)
	div.s $f0, $f0, $f1
	mul.s $f0, $f2, $f0
	swc1 $f0, 0x8($a1)
	sw $zero, 0xc($a1)
	lqc2 $vf4, 0x0($a1)
	lqc2 $vf5, 0x0($v0)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($v1)
	jal scratchpad_dma_wait_from
	 daddu $a0, $zero, $zero
	jal fog_particles_bin_colliders
	 nop
	lui $at, %hi(D_01f1a1ea)
	lui $s3, %hi(fog_particles_state)
	lh $s1, %lo(D_01f1a1ea)($at)
	lui $at, %hi(D_01f1a1ec)
	lh $s4, %lo(D_01f1a1ec)($at)
	lui $at, %hi(fog_particles_flags)
	lhu $v1, %lo(fog_particles_flags)($at)
	andi $v1, $v1, 0x80
	beq $v1, $zero, .L001e8af8
	 addiu $s3, $s3, %lo(fog_particles_state)
	daddu $s4, $zero, $zero
	daddu $s1, $zero, $zero
.L001e8af8:
	lui $at, %hi(fog_particles_particle_count)
	b .L001e8bd0
	 lh $s0, %lo(fog_particles_particle_count)($at)
.L001e8b04:
	lq $t5, 0x0($s3)
	lq $t6, 0x10($s3)
	lq $t7, 0x20($s3)
	sq $t5, 0x0($s2)
	sq $t6, 0x10($s2)
	sq $t7, 0x20($s2)
	lq $t5, 0x30($s3)
	lq $t6, 0x40($s3)
	lq $t7, 0x50($s3)
	sq $t5, 0x30($s2)
	sq $t6, 0x40($s2)
	sq $t7, 0x50($s2)
	lqc2 $vf4, 0x0($s2)
	vadd.w $vf6, $vf0, $vf0
	vsub.xyz $vf5, $vf4, $vf29
	vadd.w $vf7, $vf6, $vf0
	vmulw.xyz $vf5, $vf5, $vf24w
	vaddw.xyz $vf5, $vf5, $vf6w
	vmaxx.xyz $vf5, $vf5, $vf0x
	vminiw.xyz $vf5, $vf5, $vf7w
	vftoi0.xyz $vf5, $vf5
	qmfc2 $t0, $vf5
	dsrl $t2, $t0, 0x1e
	or $t1, $t0, $t2
	pextuw $t2, $zero, $t0
	sll $t2, $t2, 0x4
	or $t1, $t1, $t2
	beq $s1, $zero, .L001e8b80
	 sw $t1, 0x4c($s2)
	jal fog_particles_collide_spheres
	 nop
.L001e8b80:
	beq $s4, $zero, .L001e8b90
	 nop
	jal fog_particles_collide_cylinders
	 nop
.L001e8b90:
	jal fog_particles_wrap_position
	 nop
	lq $t5, 0x0($s2)
	lq $t6, 0x10($s2)
	lq $t7, 0x20($s2)
	sq $t5, 0x0($s3)
	sq $t6, 0x10($s3)
	sq $t7, 0x20($s3)
	lq $t5, 0x30($s2)
	lq $t6, 0x40($s2)
	lq $t7, 0x50($s2)
	sq $t5, 0x30($s3)
	sq $t6, 0x40($s3)
	sq $t7, 0x50($s3)
	addiu $s0, $s0, -0x1
	addiu $s3, $s3, 0x60
.L001e8bd0:
	bgtz $s0, .L001e8b04
	 lui $at, %hi(D_01f1a1ea)
	lui $v1, %hi(fog_particles_bodies)
	lh $s0, %lo(D_01f1a1ea)($at)
	b .L001e8bfc
	 addiu $v1, $v1, %lo(fog_particles_bodies)
.L001e8be8:
	sw $zero, 0x18($v1)
	addiu $s0, $s0, -0x1
	sw $zero, 0x14($v1)
	sw $zero, 0x10($v1)
	addiu $v1, $v1, 0x30
.L001e8bfc:
	nop
	bgtz $s0, .L001e8be8
	 nop
.L001e8c08:
	ld $ra, 0x50($sp)
	lq $s4, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x60
