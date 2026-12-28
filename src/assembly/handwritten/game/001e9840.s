/* FUN_001e9840, 276 bytes.
   Kept as assembly: particle kernel with live VU registers or custom register conventions.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_collide_cylinders
fog_particles_collide_cylinders:
	lui $at, %hi(D_01f1a1ec)
	lui $v1, 0x7000
	lh $a1, %lo(D_01f1a1ec)($at)
	ori $a0, $v1, 0x3f00
	ori $v1, $v1, 0x1f80
	lqc2 $vf4, 0x0($a0)
	lqc2 $vf5, 0x10($a0)
	xor $t0, $t0, $t0
	addu $t1, $v1, $zero
	lw $t4, 0x4c($a0)
	addi $t3, $zero, 0x1
	lw $t2, 0x58($a0)
	dsllv $t3, $t3, $t4
.L001e9874:
	ld $t4, 0x28($t1)
	lqc2 $vf6, 0x0($t1)
	and $t4, $t4, $t3
	beq $t4, $zero, .L001e9938
	 vsub.xyz $vf9, $vf4, $vf6
	vaddx.y $vf9, $vf9, $vf20x
	qmfc2 $t4, $vf9
	blez $t4, .L001e9938
	 lqc2 $vf7, 0x10($t1)
	vmul.xz $vf10, $vf9, $vf9
	vaddw.x $vf11, $vf20, $vf6w
	vaddz.x $vf10, $vf10, $vf10z
	vaddw.x $vf12, $vf11, $vf7w
	vmul.x $vf13, $vf12, $vf12
	vsub.x $vf13, $vf10, $vf13
	qmfc2 $t4, $vf13
	sll $t4, $t4, 0x0
	bgez $t4, .L001e9938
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
	vmulq.xz $vf9, $vf9, Q
	blezl $t4, .L001e9910
	 addi $t2, $t2, 0x1
	vsub.x $vf11, $vf12, $vf10
	vmuly.x $vf11, $vf11, $vf14y
.L001e9910:
	vsub.xz $vf8, $vf5, $vf7
	vmul.xz $vf13, $vf8, $vf9
	vaddz.x $vf13, $vf13, $vf13z
	qmfc2 $t4, $vf13
	vmul.x $vf11, $vf13, $vf11
	sll $t4, $t4, 0x0
	bgezl $t4, .L001e9930
	 vmulz.x $vf11, $vf11, $vf20z
.L001e9930:
	vmulx.xz $vf8, $vf9, $vf11x
	vsub.xz $vf5, $vf5, $vf8
.L001e9938:
	addiu $t0, $t0, 0x1
	bne $t0, $a1, .L001e9874
	 addiu $t1, $t1, 0x30
	sqc2 $vf5, 0x10($a0)
	sw $t2, 0x58($a0)
	jr $ra
	 nop
