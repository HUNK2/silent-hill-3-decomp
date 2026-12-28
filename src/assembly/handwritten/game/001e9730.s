/* FUN_001e9730, 268 bytes.
   Kept as assembly: particle kernel with live VU registers or custom register conventions.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_collide_spheres
fog_particles_collide_spheres:
	lui $at, %hi(D_01f1a1ea)
	lui $v1, 0x7000
	lh $a1, %lo(D_01f1a1ea)($at)
	ori $a0, $v1, 0x3f00
	lqc2 $vf4, 0x0($a0)
	lqc2 $vf5, 0x10($a0)
	xor $t0, $t0, $t0
	addu $t1, $v1, $zero
	lw $t4, 0x4c($a0)
	addi $t3, $zero, 0x1
	lw $t2, 0x58($a0)
	dsllv $t3, $t3, $t4
.L001e9760:
	ld $t4, 0x28($t1)
	lqc2 $vf6, 0x0($t1)
	and $t4, $t4, $t3
	beq $t4, $zero, .L001e9820
	 vsub.xyz $vf9, $vf4, $vf6
	lqc2 $vf7, 0x10($t1)
	vmul.xyz $vf10, $vf9, $vf9
	vaddw.x $vf11, $vf20, $vf6w
	vaddy.x $vf10, $vf10, $vf10y
	vaddw.x $vf12, $vf11, $vf7w
	vaddz.x $vf10, $vf10, $vf10z
	vmul.x $vf13, $vf12, $vf12
	vsub.x $vf13, $vf10, $vf13
	qmfc2 $t4, $vf13
	sll $t4, $t4, 0x0
	bgez $t4, .L001e9820
	 nop
	vnop
	vnop
	vsqrt Q, $vf10x
	addi $t2, $t2, 0x1
	vwaitq
	vaddq.x $vf10, $vf0, Q
	vnop
	vnop
	vdiv Q, $vf0w, $vf10x
	vsub.x $vf13, $vf10, $vf11
	vaddw.x $vf11, $vf0, $vf0w
	qmfc2 $t4, $vf13
	lqc2 $vf14, 0x20($t1)
	sll $t4, $t4, 0x0
	vwaitq
	vmulq.xyz $vf9, $vf9, Q
	blezl $t4, .L001e97f4
	 addi $t2, $t2, 0x1
	vsub.x $vf11, $vf12, $vf10
	vmuly.x $vf11, $vf11, $vf14y
.L001e97f4:
	vsub.xyz $vf8, $vf5, $vf7
	vmul.xyz $vf13, $vf8, $vf9
	vaddy.x $vf13, $vf13, $vf13y
	vaddz.x $vf13, $vf13, $vf13z
	qmfc2 $t4, $vf13
	vmul.x $vf11, $vf13, $vf11
	sll $t4, $t4, 0x0
	bgezl $t4, .L001e9818
	 vmulz.x $vf11, $vf11, $vf20z
.L001e9818:
	vmulx.xyz $vf8, $vf9, $vf11x
	vsub.xyz $vf5, $vf5, $vf8
.L001e9820:
	addiu $t0, $t0, 0x1
	bne $t0, $a1, .L001e9760
	 addiu $t1, $t1, 0x30
	sqc2 $vf5, 0x10($a0)
	sw $t2, 0x58($a0)
	jr $ra
	 nop
