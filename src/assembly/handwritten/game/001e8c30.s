/* FUN_001e8c30, 632 bytes.
   Kept as assembly: particle kernel with live VU registers or custom register conventions.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_bin_colliders
fog_particles_bin_colliders:
	lui $at, %hi(fog_particles_body_count)
	lui $a0, 0x7000
	lh $a2, %lo(fog_particles_body_count)($at)
	lui $v1, %hi(fog_particles_bodies)
	lui $a3, %hi(D_01f1a1ea)
	addiu $v1, $v1, %lo(fog_particles_bodies)
	ori $a1, $a0, 0x1f80
	addiu $a3, $a3, %lo(D_01f1a1ea)
	ori $t8, $a0, 0x3f80
	sw $zero, 0x8($t8)
	beq $a2, $zero, .L001e8e90
	 sw $zero, 0xc($t8)
	sw $a0, 0x0($t8)
	sw $a1, 0x4($t8)
	lui $t7, 0x4020
	addu $t1, $v1, $zero
	qmtc2 $t7, $vf7
	xor $t0, $t0, $t0
.L001e8c78:
	lqc2 $vf4, 0x0($t1)
	vsub.xyz $vf6, $vf4, $vf29
	vmulw.xyz $vf5, $vf6, $vf24w
	vabs.xyz $vf6, $vf5
	vsubx.xyz $vf6, $vf6, $vf7x
	vnop
	vnop
	vnop
	vnop
	addi $t6, $zero, 0xe0
	cfc2 $t7, $vi17
	and $t7, $t7, $t6
	bne $t7, $t6, .L001e8e84
	 vaddx.xyz $vf5, $vf5, $vf7x
	vftoi0.xyz $vf5, $vf5
	qmfc2 $t5, $vf5
	sll $t2, $t5, 0x0
	dsrl32 $t3, $t5, 0x0
	pextuw $t4, $zero, $t5
	sw $t0, 0x10($t8)
	sw $t1, 0x14($t8)
	lw $t0, 0x20($t1)
	xor $t7, $t7, $t7
	bne $t0, $zero, .L001e8db4
	 xor $t6, $t6, $t6
.L001e8cdc:
	andi $t0, $t6, 0x1
	bne $t0, $zero, .L001e8cf8
	 slti $t1, $t2, 0x1
	bne $t1, $zero, .L001e8d68
	 nop
	b .L001e8d04
	 addiu $t5, $t2, -0x1
.L001e8cf8:
	slti $t1, $t2, 0x4
	beq $t1, $zero, .L001e8d68
	 addu $t5, $t2, $zero
.L001e8d04:
	andi $t0, $t6, 0x2
	bne $t0, $zero, .L001e8d20
	 slti $t1, $t3, 0x1
	bne $t1, $zero, .L001e8d68
	 addiu $t0, $t3, -0x1
	b .L001e8d2c
	 sll $t0, $t0, 0x2
.L001e8d20:
	slti $t1, $t3, 0x4
	beq $t1, $zero, .L001e8d68
	 sll $t0, $t3, 0x2
.L001e8d2c:
	or $t5, $t5, $t0
	andi $t0, $t6, 0x4
	bne $t0, $zero, .L001e8d4c
	 slti $t1, $t4, 0x1
	bne $t1, $zero, .L001e8d68
	 addiu $t0, $t4, -0x1
	b .L001e8d58
	 sll $t0, $t0, 0x4
.L001e8d4c:
	slti $t1, $t4, 0x4
	beq $t1, $zero, .L001e8d68
	 sll $t0, $t4, 0x4
.L001e8d58:
	or $t5, $t5, $t0
	addi $t1, $zero, 0x1
	dsllv $t1, $t1, $t5
	or $t7, $t7, $t1
.L001e8d68:
	slti $t1, $t6, 0x7
	addi $t6, $t6, 0x1
	bne $t1, $zero, .L001e8cdc
	 nop
	lw $t1, 0x14($t8)
	lw $t0, 0x0($t8)
	lq $t5, 0x10($t1)
	ld $t6, 0x20($t1)
	sqc2 $vf4, 0x0($t0)
	sq $t5, 0x10($t0)
	sd $t6, 0x20($t0)
	sd $t7, 0x28($t0)
	lw $t5, 0x8($t8)
	addiu $t0, $t0, 0x30
	addi $t5, $t5, 0x1
	sw $t0, 0x0($t8)
	sw $t5, 0x8($t8)
	b .L001e8e84
	 lw $t0, 0x10($t8)
.L001e8db4:
	slti $t1, $t3, 0x1
	addi $t3, $t3, -0x1
	movn $t3, $zero, $t1
.L001e8dc0:
	xor $t6, $t6, $t6
.L001e8dc4:
	andi $t0, $t6, 0x1
	bne $t0, $zero, .L001e8de0
	 slti $t1, $t2, 0x1
	bne $t1, $zero, .L001e8e2c
	 nop
	b .L001e8dec
	 addiu $t5, $t2, -0x1
.L001e8de0:
	slti $t1, $t2, 0x4
	beq $t1, $zero, .L001e8e2c
	 addu $t5, $t2, $zero
.L001e8dec:
	andi $t0, $t6, 0x2
	bne $t0, $zero, .L001e8e08
	 slti $t1, $t4, 0x1
	bne $t1, $zero, .L001e8e2c
	 addiu $t0, $t4, -0x1
	b .L001e8e14
	 sll $t0, $t0, 0x4
.L001e8e08:
	slti $t1, $t4, 0x4
	beq $t1, $zero, .L001e8e2c
	 sll $t0, $t4, 0x4
.L001e8e14:
	or $t5, $t5, $t0
	sll $t0, $t3, 0x2
	or $t5, $t5, $t0
	addi $t0, $zero, 0x1
	dsllv $t0, $t0, $t5
	or $t7, $t7, $t0
.L001e8e2c:
	slti $t1, $t6, 0x3
	addi $t6, $t6, 0x1
	bne $t1, $zero, .L001e8dc4
	 slti $t1, $t3, 0x3
	addi $t3, $t3, 0x1
	bne $t1, $zero, .L001e8dc0
	 nop
	lw $t1, 0x14($t8)
	lw $t0, 0x4($t8)
	lq $t5, 0x10($t1)
	ld $t6, 0x20($t1)
	sqc2 $vf4, 0x0($t0)
	sq $t5, 0x10($t0)
	sd $t6, 0x20($t0)
	sd $t7, 0x28($t0)
	sw $zero, 0x14($t0)
	lw $t5, 0xc($t8)
	addiu $t0, $t0, 0x30
	addi $t5, $t5, 0x1
	sw $t0, 0x4($t8)
	sw $t5, 0xc($t8)
	lw $t0, 0x10($t8)
.L001e8e84:
	addi $t0, $t0, 0x1
	bne $t0, $a2, .L001e8c78
	 addiu $t1, $t1, 0x30
.L001e8e90:
	lw $t0, 0x8($t8)
	lw $t1, 0xc($t8)
	sh $t0, 0x0($a3)
	sh $t1, 0x2($a3)
	jr $ra
	 nop
