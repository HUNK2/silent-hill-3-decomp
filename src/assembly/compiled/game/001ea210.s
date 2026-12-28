/* FUN_001ea210, 560 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_draw_overlay
fog_particles_draw_overlay:
	lui $v0, 0x7000
	lui $v1, %hi(D_01f1a120)
	ori $a1, $v0, 0x3ff0
	ori $a0, $v0, 0x3fe0
	lui $v0, %hi(fog_particles_camera_position)
	addiu $v1, $v1, %lo(D_01f1a120)
	addiu $v0, $v0, %lo(fog_particles_camera_position)
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x0($v0)
	vsub.xyz $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a0)
	lui $at, %hi(fog_particles_zoom)
	lui $v0, 0x3dcc
	ori $v0, $v0, 0xcccd
	mtc1 $v0, $f1
	lwc1 $f0, %lo(fog_particles_zoom)($at)
	div.s $f0, $f1, $f0
	mfc1 $t7, $f0
	lqc2 $vf4, 0x0($a0)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($a0)
	lui $at, %hi(D_01f1a1ac)
	lui $v0, 0x3ba3
	lui $v1, %hi(fog_particles_wind_velocity)
	ori $v0, $v0, 0xd70a
	addiu $v1, $v1, %lo(fog_particles_wind_velocity)
	mtc1 $v0, $f1
	lwc1 $f0, %lo(D_01f1a1ac)($at)
	mul.s $f0, $f1, $f0
	mfc1 $t7, $f0
	lqc2 $vf4, 0x0($v1)
	qmtc2 $t7, $vf5
	vmulx.xyzw $vf4, $vf4, $vf5x
	sqc2 $vf4, 0x0($a1)
	lqc2 $vf4, 0x0($a1)
	lqc2 $vf5, 0x0($a0)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a1)
	lui $v0, %hi(D_01f1a0d0)
	addiu $v0, $v0, %lo(D_01f1a0d0)
	lqc2 $vf4, 0x0($a1)
	lqc2 $vf5, 0x0($v0)
	lqc2 $vf6, 0x10($v0)
	vmulax.xyzw ACC, $vf5, $vf4x
	lqc2 $vf5, 0x20($v0)
	vmadday.xyzw ACC, $vf6, $vf4y
	vmaddaz.xyzw ACC, $vf5, $vf4z
	vmaddw.xyzw $vf4, $vf0, $vf4w
	sqc2 $vf4, 0x0($a1)
	lui $at, %hi(fog_particles_overlay_scroll_u)
	lui $v0, 0x3e80
	mtc1 $v0, $f3
	lwc1 $f4, %lo(fog_particles_overlay_scroll_u)($at)
	lwc1 $f2, 0x0($a1)
	lwc1 $f1, 0x4($a1)
	lui $at, %hi(fog_particles_overlay_scroll_v)
	mul.s $f2, $f3, $f2
	sub.s $f2, $f4, $f2
	lwc1 $f0, %lo(fog_particles_overlay_scroll_v)($at)
	mul.s $f1, $f3, $f1
	sub.s $f3, $f0, $f1
	mfc1 $v0, $f2
	addi $t7, $zero, 0x1
	slt $v0, $v0, $zero
	cvt.w.s $f0, $f2
	movz $t7, $zero, $v0
	mfc1 $v0, $f0
	nop
	sub $v0, $v0, $t7
	mtc1 $v0, $f0
	nop
	cvt.s.w $f0, $f0
	sub.s $f2, $f2, $f0
	mfc1 $v0, $f3
	addi $t7, $zero, 0x1
	slt $v0, $v0, $zero
	cvt.w.s $f0, $f3
	movz $t7, $zero, $v0
	mfc1 $v0, $f0
	nop
	sub $v0, $v0, $t7
	lui $at, %hi(fog_particles_overlay_scroll_u)
	mtc1 $v0, $f1
	swc1 $f2, %lo(fog_particles_overlay_scroll_u)($at)
	lui $at, %hi(fog_particles_color)
	lui $v0, 0x3e00
	lw $v1, %lo(fog_particles_color)($at)
	cvt.s.w $f1, $f1
	mtc1 $v0, $f0
	lui $at, %hi(D_01f1a1ee)
	sub.s $f3, $f3, $f1
	srl $v1, $v1, 0x18
	lh $v0, %lo(D_01f1a1ee)($at)
	sub.s $f4, $f2, $f0
	mult $v0, $v1, $v0
	lui $at, %hi(fog_particles_overlay_scroll_v)
	add.s $f2, $f0, $f2
	srl $v1, $v0, 0x9
	sub.s $f1, $f3, $f0
	add.s $f0, $f0, $f3
	bne $v1, $zero, .L001ea3b0
	 swc1 $f3, %lo(fog_particles_overlay_scroll_v)($at)
	addiu $v1, $zero, 0x1
.L001ea3b0:
	lui $at, %hi(fog_particles_flags)
	lhu $v0, %lo(fog_particles_flags)($at)
	andi $v0, $v0, 0x400
	beq $v0, $zero, .L001ea3c8
	 lui $at, %hi(fog_particles_color)
	sll $v1, $v1, 0x1
.L001ea3c8:
	lui $v0, 0x3f80
	lw $a0, %lo(fog_particles_color)($at)
	sll $v1, $v1, 0x18
	dsll32 $v0, $v0, 0x0
	daddiu $t0, $zero, 0x20
	lui $at, %hi(fog_particles_overlay_packet)
	dsll32 $a0, $a0, 0x8
	lw $a1, %lo(fog_particles_overlay_packet)($at)
	dsrl32 $a0, $a0, 0x8
	or $v1, $a0, $v1
	dsll32 $v1, $v1, 0x0
	dsrl32 $v1, $v1, 0x0
	or $v0, $v1, $v0
	sd $v0, 0x18($a1)
	lui $at, %hi(fog_particles_overlay_packet)
	lw $v0, %lo(fog_particles_overlay_packet)($at)
	addu $t0, $t0, $v0
	swc1 $f4, 0x0($t0)
	swc1 $f1, 0x4($t0)
	lui $at, %hi(fog_particles_overlay_packet)
	lw $v0, %lo(fog_particles_overlay_packet)($at)
	daddiu $t0, $zero, 0x30
	addu $t0, $t0, $v0
	swc1 $f2, 0x0($t0)
	swc1 $f0, 0x4($t0)
	lui $at, %hi(fog_particles_overlay_packet)
	lw $a0, %lo(fog_particles_overlay_packet)($at)
	addiu $a1, $zero, -0x1
	j draw_packet_add_external
	 addiu $a2, $zero, 0x1
