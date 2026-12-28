/* FUN_001a5bb0, 492 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl collision_map_get_subcells_near
collision_map_get_subcells_near:
	addiu $sp, $sp, -0x60
	daddu $v1, $zero, $zero
	sq $s1, 0x10($sp)
	addiu $a2, $sp, 0x20
	sq $s0, 0x0($sp)
	lq $t7, 0x0($a0)
	sq $t7, 0x0($a2)
	lui $v0, 0x3f80
	sw $v0, 0x2c($sp)
	addiu $t1, $sp, 0x30
	sw $zero, 0x24($sp)
	sq $zero, 0x0($t1)
	lui $at, %hi(collision_map_is_enabled)
	lw $v0, %lo(collision_map_is_enabled)($at)
	beq $v0, $zero, .L001a5d74
	 lui $a1, 0x459c
	lui $t6, %hi(collision_map_cell_list)
	ori $a3, $a1, 0x4000
	lui $t2, %hi(D_01d91924)
	mtc1 $a3, $f5
	lui $t8, %hi(collision_map_data_slots)
	daddu $v0, $zero, $zero
	addiu $t6, $t6, %lo(collision_map_cell_list)
	lui $a3, 0x4c74
	addiu $t2, $t2, %lo(D_01d91924)
	ori $t0, $a3, 0x2400
	addiu $a1, $sp, 0x5c
	mtc1 $t0, $f0
	addiu $a3, $sp, 0x40
	lui $t0, 0x4e56
	ori $t0, $t0, 0x93a4
	mtc1 $t0, $f6
	b .L001a5d64
	 addiu $t8, $t8, %lo(collision_map_data_slots)
.L001a5c38:
	addu $t0, $t8, $t0
	lw $s1, 0x0($t0)
	beq $s1, $zero, .L001a5d5c
	 nop
	lw $t0, 0x1c($s1)
	bne $t0, $zero, .L001a5d5c
	 nop
	lwc1 $f1, 0x0($s1)
	swc1 $f1, 0x30($sp)
	lwc1 $f1, 0x4($s1)
	swc1 $f1, 0x38($sp)
	lq $t7, 0x0($t1)
	sq $t7, 0x0($a3)
	lqc2 $vf1, 0x0($a0)
	lqc2 $vf2, 0x0($t1)
	vsub.xz $vf3, $vf1, $vf2
	vmul.xz $vf3, $vf3, $vf3
	vaddz.x $vf3, $vf3, $vf3z
	qmfc2 $t0, $vf3
	mtc1 $t0, $f12
	sw $t0, 0x0($a1)
	lwc1 $f1, 0x5c($sp)
	c.le.s $f1, $f6
	nop
	bc1f .L001a5d5c
	 daddu $t9, $zero, $zero
	b .L001a5d50
	 nop
.L001a5ca8:
	daddu $s0, $zero, $zero
	mtc1 $t9, $f1
	sll $t4, $t9, 0x2
	cvt.s.w $f1, $f1
	b .L001a5d3c
	 mul.s $f4, $f5, $f1
.L001a5cc0:
	mtc1 $s0, $f1
	lwc1 $f3, 0x38($sp)
	cvt.s.w $f1, $f1
	lwc1 $f2, 0x30($sp)
	mul.s $f1, $f5, $f1
	add.s $f3, $f3, $f4
	add.s $f1, $f2, $f1
	swc1 $f3, 0x38($sp)
	swc1 $f1, 0x30($sp)
	lqc2 $vf1, 0x0($a2)
	lqc2 $vf2, 0x0($t1)
	vsub.xz $vf3, $vf1, $vf2
	vmul.xz $vf3, $vf3, $vf3
	vaddz.x $vf3, $vf3, $vf3z
	qmfc2 $t0, $vf3
	mtc1 $t0, $f12
	sw $t0, 0x0($a1)
	lwc1 $f1, 0x5c($sp)
	c.lt.s $f1, $f0
	nop
	bc1f .L001a5d30
	 sll $t0, $v1, 0x3
	addu $t3, $s0, $t4
	addu $t5, $t6, $t0
	addiu $v1, $v1, 0x1
	addu $t0, $t2, $t0
	sw $s1, 0x0($t5)
	sb $t3, 0x0($t0)
.L001a5d30:
	lq $t7, 0x0($a3)
	sq $t7, 0x0($t1)
	addiu $s0, $s0, 0x1
.L001a5d3c:
	nop
	slti $t0, $s0, 0x4
	bne $t0, $zero, .L001a5cc0
	 nop
	addiu $t9, $t9, 0x1
.L001a5d50:
	slti $t0, $t9, 0x4
	bne $t0, $zero, .L001a5ca8
	 nop
.L001a5d5c:
	nop
	addiu $v0, $v0, 0x1
.L001a5d64:
	nop
	slti $t0, $v0, 0x10
	bne $t0, $zero, .L001a5c38
	 sll $t0, $v0, 0x2
.L001a5d74:
	nop
	lui $v0, %hi(collision_map_cell_list)
	sll $v1, $v1, 0x3
	addiu $v0, $v0, %lo(collision_map_cell_list)
	addu $v1, $v0, $v1
	sw $zero, 0x0($v1)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x60
