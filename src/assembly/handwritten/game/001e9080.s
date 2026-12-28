/* FUN_001e9080, 344 bytes.
   Kept as assembly: particle kernel with live VU registers or custom register conventions.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_collide_walls
fog_particles_collide_walls:
	lui $v1, 0x7000
	lui $at, %hi(fog_particles_wall_count)
	ori $a0, $v1, 0x3f00
	ori $t1, $v1, 0x1000
	lh $v1, %lo(fog_particles_wall_count)($at)
	nop
	lqc2 $vf4, 0x0($a0)
	lqc2 $vf5, 0x10($a0)
	xor $t0, $t0, $t0
	xor $t2, $t2, $t2
.L001e90a8:
	lqc2 $vf13, 0x10($t1)
	lqc2 $vf12, 0x0($t1)
	vsub.xyz $vf9, $vf4, $vf13
	vmul.xyz $vf6, $vf9, $vf12
	vaddy.x $vf6, $vf6, $vf6y
	vaddz.x $vf6, $vf6, $vf6z
	vabs.x $vf7, $vf6
	vsuby.x $vf10, $vf7, $vf20y
	vsubx.x $vf11, $vf10, $vf21x
	qmfc2 $t3, $vf11
	sll $t3, $t3, 0x0
	bgez $t3, .L001e91b0
	 vmulx.xyz $vf8, $vf12, $vf6x
	vsub.xyz $vf8, $vf4, $vf8
	lqc2 $vf14, 0x20($t1)
	lqc2 $vf15, 0x30($t1)
	ctc2 $zero, $vi16
	vsub.xyz $vf11, $vf8, $vf14
	vsub.xyz $vf11, $vf15, $vf8
	vnop
	vnop
	vnop
	vnop
	vnop
	cfc2 $t3, $vi16
	vaddx.y $vf6, $vf0, $vf6x
	andi $t3, $t3, 0x80
	bne $t3, $zero, .L001e91b0
	 nop
	qmfc2 $t3, $vf6
	blezl $t3, .L001e9128
	 addi $t2, $t2, 0x64
.L001e9128:
	vmul.xyz $vf6, $vf5, $vf12
	qmfc2 $t3, $vf10
	vaddy.x $vf6, $vf6, $vf6y
	sll $t3, $t3, 0x0
	vaddz.x $vf6, $vf6, $vf6z
	bgez $t3, .L001e9154
	 nop
	addi $t2, $t2, 0x1
	vmulx.xyz $vf8, $vf12, $vf10x
	b .L001e9160
	 vsub.xyz $vf4, $vf4, $vf8
.L001e9154:
	vsub.x $vf10, $vf21, $vf10
	vmuly.x $vf10, $vf10, $vf21y
	vmul.x $vf6, $vf6, $vf10
.L001e9160:
	vmulx.xyz $vf8, $vf12, $vf6x
	vsub.xyz $vf8, $vf5, $vf8
	vmul.xyz $vf7, $vf8, $vf8
	vmul.xyz $vf6, $vf5, $vf5
	vaddy.x $vf7, $vf7, $vf7y
	vaddy.x $vf6, $vf6, $vf6y
	vaddz.x $vf7, $vf7, $vf7z
	vaddz.x $vf6, $vf6, $vf6z
	vdiv Q, $vf6x, $vf7x
	vwaitq
	vaddq.x $vf6, $vf0, Q
	cfc2 $t3, $vi16
	vnop
	vnop
	vsqrt Q, $vf6x
	andi $t3, $t3, 0x20
	vwaitq
	vmulq.xyz $vf5, $vf8, Q
	bnel $t3, $zero, .L001e91b0
	 vmove.xyz $vf5, $vf8
.L001e91b0:
	addiu $t0, $t0, 0x1
	bne $t0, $v1, .L001e90a8
	 addiu $t1, $t1, 0x40
	vmulw.xyz $vf8, $vf5, $vf28w
	vadd.xyz $vf4, $vf4, $vf8
	sqc2 $vf5, 0x10($a0)
	sqc2 $vf4, 0x0($a0)
	sw $t2, 0x58($a0)
	jr $ra
	 nop
