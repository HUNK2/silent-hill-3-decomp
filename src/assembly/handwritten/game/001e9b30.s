/* FUN_001e9b30, 1752 bytes.
   Kept as assembly: particle kernel with live VU registers or custom register conventions.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_draw
fog_particles_draw:
	addiu $sp, $sp, -0x50
	lui $at, %hi(D_01f1a200)
	sd $ra, 0x40($sp)
	sq $s2, 0x30($sp)
	sq $s1, 0x20($sp)
	sq $s0, 0x10($sp)
	swc1 $f23, 0xc($sp)
	swc1 $f22, 0x8($sp)
	swc1 $f21, 0x4($sp)
	swc1 $f20, 0x0($sp)
	lw $a0, %lo(D_01f1a200)($at)
	bgez $a0, .L001e9b6c
	 sra $v1, $a0, 0x6
	addiu $v1, $a0, 0x3f
	sra $v1, $v1, 0x6
.L001e9b6c:
	mtc1 $v1, $f1
	lui $at, %hi(fog_particles_zoom)
	lwc1 $f0, %lo(fog_particles_zoom)($at)
	lui $a0, 0x4280
	cvt.s.w $f1, $f1
	lui $at, %hi(fog_particles_particle_count)
	div.s $f1, $f1, $f0
	lh $v1, %lo(fog_particles_particle_count)($at)
	nop
	mtc1 $a0, $f0
	blez $v1, .L001ea1e0
	 add.s $f20, $f0, $f1
	lui $at, %hi(fog_particles_flags)
	lhu $a0, %lo(fog_particles_flags)($at)
	andi $v1, $a0, 0x200
	beq $v1, $zero, .L001e9bbc
	 andi $v1, $a0, 0xfdff
	lui $at, %hi(fog_particles_flags)
	b .L001ea1e0
	 sh $v1, %lo(fog_particles_flags)($at)
.L001e9bbc:
	andi $v0, $a0, 0x400
	beq $v0, $zero, .L001e9bec
	 lui $at, %hi(fog_particles_setup_packet)
	jal fog_particles_draw_overlay
	 nop
	lui $v1, %hi(fog_particles_camera_position)
	lui $a0, %hi(D_01f1a120)
	addiu $v1, $v1, %lo(fog_particles_camera_position)
	addiu $a0, $a0, %lo(D_01f1a120)
	lq $t7, 0x0($v1)
	b .L001ea1e0
	 sq $t7, 0x0($a0)
.L001e9bec:
	lui $v0, 0x8000
	lw $a0, %lo(fog_particles_setup_packet)($at)
	ori $a1, $v0, 0xffff
	jal draw_packet_add_external
	 daddu $a2, $zero, $zero
	lui $at, %hi(fog_particles_flags)
	lhu $t0, %lo(fog_particles_flags)($at)
	andi $t0, $t0, 0x8
	beq $t0, $zero, .L001e9c50
	 nop
	lui $at, %hi(D_01f1a134)
	lwc1 $f12, %lo(D_01f1a134)($at)
	lui $at, %hi(fog_particles_particle_size)
	lwc1 $f1, %lo(fog_particles_particle_size)($at)
	neg.s $f0, $f1
	c.lt.s $f12, $f0
	nop
	bc1f .L001e9c48
	 nop
	jal fog_particles_set_height_limit
	 add.s $f12, $f12, $f1
	b .L001e9c50
	 nop
.L001e9c48:
	jal fog_particles_set_height_limit
	 nop
.L001e9c50:
	lui $at, %hi(fog_particles_flags)
	lhu $t0, %lo(fog_particles_flags)($at)
	andi $t0, $t0, 0x10
	beq $t0, $zero, .L001e9c6c
	 lui $at, %hi(fog_particles_screen_size_scale)
	lui $t0, 0x4280
	mtc1 $t0, $f20
.L001e9c6c:
	lui $t0, 0x4427
	lwc1 $f23, %lo(fog_particles_screen_size_scale)($at)
	ori $t0, $t0, 0x8000
	mtc1 $t0, $f22
	lui $at, %hi(fog_particles_inverse_particle_size)
	lwc1 $f21, %lo(fog_particles_inverse_particle_size)($at)
	mul.s $f21, $f23, $f21
	c.le.s $f21, $f22
	nop
	bc1t .L001e9cb8
	 lui $t0, 0x46ff
	lui $at, %hi(fog_particles_zoom)
	lui $t0, 0x4280
	lwc1 $f20, %lo(fog_particles_zoom)($at)
	mtc1 $t0, $f21
	nop
	add.s $f20, $f21, $f20
	sub.s $f20, $f20, $f22
	lui $t0, 0x46ff
.L001e9cb8:
	lui $at, %hi(D_0036b1b0)
	ori $t0, $t0, 0xfe00
	lui $t6, %hi(D_0036b1e0)
	mtc1 $t0, $f22
	lui $s2, %hi(D_01f1a200)
	swc1 $f20, %lo(D_0036b1b0)($at)
	lui $t1, 0x4400
	sub.s $f22, $f22, $f20
	lui $t0, 0x4000
	lui $at, %hi(D_01f1a200)
	addiu $t6, $t6, %lo(D_0036b1e0)
	sw $zero, %lo(D_01f1a200)($at)
	addiu $s2, $s2, %lo(D_01f1a200)
	lui $at, %hi(fog_particles_particle_count)
	mtc1 $t0, $f21
	lh $s0, %lo(fog_particles_particle_count)($at)
	div.s $f22, $f22, $f21
	lui $at, %hi(fog_particles_flags)
	lhu $t0, %lo(fog_particles_flags)($at)
	lui $at, %hi(fog_particles_color)
	andi $s1, $t0, 0x4
	lw $t5, %lo(fog_particles_color)($at)
	lui $at, %hi(D_0036b18c)
	swc1 $f22, %lo(D_0036b18c)($at)
	add.s $f22, $f22, $f20
	lui $at, %hi(D_0036b17c)
	mtc1 $t1, $f21
	swc1 $f22, %lo(D_0036b17c)($at)
	add.s $f20, $f21, $f20
	lui $at, %hi(D_0036b1b4)
	swc1 $f20, %lo(D_0036b1b4)($at)
	lw $t0, 0x8($t6)
	lw $t1, 0xc($t6)
	lw $t2, 0x10($t6)
	lqc2 $vf20, 0x0($t0)
	lqc2 $vf21, 0x10($t0)
	lqc2 $vf22, 0x20($t0)
	lqc2 $vf23, 0x30($t0)
	lqc2 $vf24, 0x40($t0)
	lqc2 $vf25, 0x50($t0)
	lqc2 $vf26, 0x60($t0)
	lqc2 $vf12, 0x0($t1)
	lqc2 $vf13, 0x10($t1)
	lqc2 $vf14, 0x20($t1)
	lqc2 $vf15, 0x30($t1)
	lqc2 $vf16, 0x0($t2)
	lqc2 $vf17, 0x10($t2)
	lqc2 $vf18, 0x20($t2)
	lqc2 $vf19, 0x30($t2)
	lw $t3, 0x14($t6)
	lw $t4, 0x18($t6)
	lqc2 $vf28, 0x0($t3)
	lqc2 $vf27, 0x0($t4)
	vsub.xyz $vf9, $vf27, $vf28
	vmul.xyz $vf8, $vf9, $vf9
	vaddy.x $vf8, $vf8, $vf8y
	vaddz.x $vf8, $vf8, $vf8z
	vdiv Q, $vf8y, $vf8x
	lw $t4, 0x20($t6)
	lqc2 $vf1, 0x0($t4)
	lqc2 $vf2, 0x10($t4)
	lqc2 $vf3, 0x20($t4)
	lqc2 $vf31, 0x30($t4)
	lw $t4, 0x1c($t6)
	vitof0.z $vf25, $vf25
	vwaitq
	vsubq.w $vf8, $vf0, Q
	vnop
	vaddz.x $vf27, $vf0, $vf25z
	vsqrt Q, $vf8w
	pextlb $t5, $zero, $t5
	pextlh $t5, $zero, $t5
	qmtc2 $t5, $vf30
	vftoi0.x $vf27, $vf27
	vwaitq
	vaddq.z $vf7, $vf0, Q
	vnop
	vnop
	vdiv Q, $vf0w, $vf7z
	vitof0.xyzw $vf30, $vf30
	vmulw.xyzw $vf30, $vf30, $vf24w
	vwaitq
	vmulq.w $vf7, $vf0, Q
	xor $t0, $t0, $t0
	lw $t1, 0x0($t6)
	lw $t2, 0x4($t6)
.L001e9e10:
	lqc2 $vf4, 0x0($t1)
	vmulax.xyzw ACC, $vf12, $vf4x
	vmadday.xyzw ACC, $vf13, $vf4y
	vmaddaz.xyzw ACC, $vf14, $vf4z
	vmaddw.xyzw $vf5, $vf15, $vf4w
	vdiv Q, $vf0w, $vf5w
	lqc2 $vf29, 0x40($t1)
	vaddz.xy $vf8, $vf0, $vf29z
	qmfc2 $t4, $vf8
	blez $t4, .L001ea18c
	 nop
	vwaitq
	vmulq.xyz $vf5, $vf5, Q
	vaddq.x $vf6, $vf0, Q
	vaddz.y $vf10, $vf0, $vf5z
	vsub.xyw $vf9, $vf5, $vf20
	qmfc2 $t4, $vf10
	vmulx.z $vf8, $vf20, $vf6x
	bltz $t4, .L001ea18c
	 vabs.xyw $vf9, $vf9
	vsubz.xy $vf9, $vf9, $vf8z
	vsub.xyw $vf8, $vf21, $vf9
	vnop
	vnop
	vnop
	vnop
	vnop
	cfc2 $t4, $vi16
	andi $t4, $t4, 0x2
	bne $t4, $zero, .L001ea18c
	 nop
	beql $s1, $zero, .L001e9edc
	 qmfc2 $t3, $vf27
	vmulax.xyzw ACC, $vf1, $vf4x
	vmadday.xyzw ACC, $vf2, $vf4y
	vmaddaz.xyzw ACC, $vf3, $vf4z
	vmaddw.xyzw $vf10, $vf31, $vf4w
	ctc2 $zero, $vi18
	vnop
	vnop
	vclipw.xyz $vf10, $vf10w
	qmfc2 $t3, $vf27
	vnop
	vnop
	vnop
	vnop
	vnop
	cfc2 $t6, $vi18
	bne $t6, $zero, .L001e9edc
	 vnop
	qmfc2 $t3, $vf25
.L001e9edc:
	vsub.y $vf8, $vf23, $vf4
	qmfc2 $t4, $vf8
	blez $t4, .L001ea18c
	 vaddw.xy $vf7, $vf0, $vf0w
	vsuby.x $vf8, $vf22, $vf8y
	qmfc2 $t4, $vf8
	sll $t4, $t4, 0x0
	blez $t4, .L001e9f1c
	 vaddy.x $vf8, $vf0, $vf8y
	vmulw.x $vf7, $vf8, $vf22w
	vsubz.x $vf8, $vf7, $vf7z
	qmfc2 $t4, $vf8
	sll $t4, $t4, 0x0
	bgez $t4, .L001e9f1c
	 vaddx.y $vf8, $vf0, $vf7x
	vmulw.y $vf7, $vf8, $vf7w
.L001e9f1c:
	vaddw.y $vf8, $vf0, $vf5w
	vsub.y $vf8, $vf8, $vf24
	qmfc2 $t4, $vf8
	bgez $t4, .L001e9f38
	 vsubx.w $vf8, $vf5, $vf24x
	vmulz.w $vf8, $vf8, $vf24z
	vmulw.z $vf29, $vf29, $vf8w
.L001e9f38:
	vmulx.z $vf29, $vf29, $vf7x
	vaddz.x $vf11, $vf0, $vf5z
	vftoi0.x $vf11, $vf11
	qmfc2 $t7, $vf11
	lqc2 $vf8, 0x10($t1)
	vmulz.x $vf6, $vf6, $vf22z
	vmulax.xy ACC, $vf16, $vf8x
	vmadday.xy ACC, $vf17, $vf8y
	vmaddz.xy $vf8, $vf18, $vf8z
	vmuly.x $vf7, $vf8, $vf8y
	qmfc2 $t4, $vf7
	sll $t4, $t4, 0x0
	bltzl $t4, .L001e9f70
	 vsub.x $vf7, $vf0, $vf7
.L001e9f70:
	vftoi4.xy $vf11, $vf5
	qmfc2 $t5, $vf11
	pexch $t5, $t5
	pextlw $t5, $t7, $t5
	sd $t5, 0x28($t2)
	vsqrt Q, $vf7x
	vabs.xy $vf8, $vf8
	vaddz.x $vf7, $vf0, $vf26z
	vwaitq
	vmulq.x $vf7, $vf7, Q
	vnop
	vnop
	vsqrt Q, $vf8x
	vaddx.xy $vf9, $vf0, $vf26x
	vwaitq
	vmulq.x $vf9, $vf9, Q
	vnop
	vnop
	vsqrt Q, $vf8y
	vwaitq
	vmulq.y $vf9, $vf9, Q
	bltzl $t4, .L001e9fcc
	 vsub.x $vf7, $vf0, $vf7
.L001e9fcc:
	vaddw.xy $vf10, $vf0, $vf0w
	vsubx.xy $vf10, $vf10, $vf7x
	vsub.xy $vf10, $vf10, $vf9
	vmaxy.xy $vf10, $vf10, $vf26y
	vmulx.xy $vf10, $vf10, $vf6x
	vmul.y $vf10, $vf10, $vf22
	vsub.xy $vf11, $vf5, $vf10
	vftoi4.xy $vf11, $vf11
	qmfc2 $t4, $vf11
	pexch $t4, $t4
	pextlw $t4, $t7, $t4
	sd $t4, 0x40($t2)
	sd $t4, 0x80($t2)
	vmul.y $vf10, $vf10, $vf7
	vadd.xy $vf11, $vf5, $vf10
	vftoi4.xy $vf11, $vf11
	qmfc2 $t4, $vf11
	pexch $t4, $t4
	pextlw $t4, $t7, $t4
	sd $t4, 0x60($t2)
	vaddw.xy $vf10, $vf0, $vf0w
	vaddx.xy $vf10, $vf10, $vf7x
	vsub.xy $vf10, $vf10, $vf9
	vmaxy.xy $vf10, $vf10, $vf26y
	vmulx.xy $vf10, $vf10, $vf6x
	vmul.y $vf10, $vf10, $vf22
	vsub.x $vf10, $vf0, $vf10
	vsub.xy $vf11, $vf5, $vf10
	vftoi4.xy $vf11, $vf11
	qmfc2 $t4, $vf11
	pexch $t4, $t4
	pextlw $t4, $t7, $t4
	sd $t4, 0x50($t2)
	vmul.y $vf10, $vf10, $vf7
	vadd.xy $vf11, $vf5, $vf10
	vftoi4.xy $vf11, $vf11
	qmfc2 $t4, $vf11
	pexch $t4, $t4
	pextlw $t4, $t7, $t4
	sd $t4, 0x70($t2)
	vsub.xyz $vf9, $vf4, $vf28
	vmul.xyz $vf8, $vf9, $vf9
	vaddy.x $vf8, $vf8, $vf8y
	vaddz.x $vf8, $vf8, $vf8z
	vrsqrt Q, $vf0w, $vf8x
	lqc2 $vf8, 0x30($t1)
	vwaitq
	vmulq.xyz $vf9, $vf9, Q
	vsub.xyz $vf8, $vf9, $vf8
	sqc2 $vf9, 0x30($t1)
	vmulax.xy ACC, $vf16, $vf8x
	vmadday.xy ACC, $vf17, $vf8y
	vmaddz.xy $vf8, $vf18, $vf8z
	vmulz.xy $vf8, $vf8, $vf23z
	vsub.xy $vf9, $vf29, $vf8
	qmfc2 $t4, $vf9
	vftoi0.xy $vf8, $vf9
	vitof0.xy $vf8, $vf8
	vsub.xy $vf9, $vf9, $vf8
	sll $t5, $t4, 0x0
	blezl $t5, .L001ea0c4
	 vaddw.x $vf9, $vf9, $vf0w
.L001ea0c4:
	blezl $t4, .L001ea0cc
	 vaddw.y $vf9, $vf9, $vf0w
.L001ea0cc:
	qmfc2 $t4, $vf9
	sd $t4, 0x40($t1)
	sd $t4, 0x20($t2)
	vsubx.xy $vf8, $vf9, $vf23x
	qmfc2 $t4, $vf8
	sd $t4, 0x38($t2)
	sd $t4, 0x78($t2)
	vadd.x $vf8, $vf9, $vf23
	qmfc2 $t4, $vf8
	sd $t4, 0x48($t2)
	vmulx.y $vf8, $vf7, $vf23x
	vadd.y $vf8, $vf9, $vf8
	qmfc2 $t4, $vf8
	sd $t4, 0x58($t2)
	vsub.x $vf8, $vf9, $vf23
	qmfc2 $t4, $vf8
	sd $t4, 0x68($t2)
	qmtc2 $t3, $vf8
	pnor $t3, $zero, $zero
	psrlw $t3, $t3, 0x18
	vitof0.x $vf8, $vf8
	vmulz.w $vf8, $vf30, $vf29z
	vmulx.xyz $vf8, $vf30, $vf8x
	vftoi0.xyzw $vf8, $vf8
	qmfc2 $t4, $vf8
	pminw $t4, $t4, $t3
	ppach $t4, $zero, $t4
	lui $t5, 0xff
	ppacb $t4, $zero, $t4
	ori $at, $zero, 0xffff
	addu $t5, $t5, $at
	srl $t6, $t4, 0x18
	sw $t4, 0x18($t2)
	and $t5, $t5, $t4
	andi $t6, $t6, 0xff
	sw $t5, 0x30($t2)
	beq $t6, $zero, .L001ea18c
	 vaddw.x $vf11, $vf0, $vf5w
	lw $t4, 0x0($s2)
	vsub.y $vf11, $vf0, $vf0
	addu $t5, $zero, $t2
	vftoi4.xy $vf11, $vf11
	addu $t4, $t4, $t7
	addiu $t7, $zero, 0x1
	qmfc2 $t6, $vf11
	jal draw_packet_add_external_registers
	 sw $t4, 0x0($s2)
	addiu $t2, $t2, 0x90
.L001ea18c:
	addi $t0, $t0, 0x1
	bne $t0, $s0, .L001e9e10
	 addiu $t1, $t1, 0x60
	addiu $sp, $sp, -0x10
	sq $a0, 0x0($sp)
	addu $a0, $zero, $t2
	lq $a0, 0x0($sp)
	addiu $sp, $sp, 0x10
	lui $at, %hi(fog_particles_flags)
	lhu $v1, %lo(fog_particles_flags)($at)
	andi $v1, $v1, 0x1000
	beq $v1, $zero, .L001ea1e0
	 nop
	jal fog_particles_draw_overlay
	 nop
	lui $v1, %hi(fog_particles_camera_position)
	lui $a0, %hi(D_01f1a120)
	addiu $v1, $v1, %lo(fog_particles_camera_position)
	addiu $a0, $a0, %lo(D_01f1a120)
	lq $t7, 0x0($v1)
	sq $t7, 0x0($a0)
.L001ea1e0:
	ld $ra, 0x40($sp)
	lwc1 $f23, 0xc($sp)
	lq $s2, 0x30($sp)
	lwc1 $f22, 0x8($sp)
	lq $s1, 0x20($sp)
	lwc1 $f21, 0x4($sp)
	lq $s0, 0x10($sp)
	lwc1 $f20, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x50
