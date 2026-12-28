/* FUN_001a07e0, 272 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl collision_add_moved_floors
collision_add_moved_floors:
	lui $at, %hi(collision_moved_floor_buffer)
	lw $t3, %lo(collision_moved_floor_buffer)($at)
	nop
	lui $t1, %hi(collision_moved_floor_buffer)
	addiu $t1, $t1, %lo(collision_moved_floor_buffer)
.L001a07f4:
	lui $at, %hi(collision_moved_floor_buffer)
	lq $a3, 0x0($a0)
	lw $t2, %lo(collision_moved_floor_buffer)($at)
	addiu $t4, $a0, 0x10
	lq $a2, 0x10($a0)
	lq $v1, 0x20($a0)
	lq $v0, 0x30($a0)
	sll $t0, $t2, 0x2
	lui $at, %hi(collision_moved_floor_buffer)
	addu $t0, $t0, $t2
	sll $t0, $t0, 0x4
	addu $t0, $t1, $t0
	sq $a3, 0x10($t0)
	sq $a2, 0x20($t0)
	sq $v1, 0x30($t0)
	sq $v0, 0x40($t0)
	lq $v0, 0x40($a0)
	sq $v0, 0x50($t0)
	lw $v1, %lo(collision_moved_floor_buffer)($at)
	sll $v0, $v1, 0x2
	addu $v0, $v0, $v1
	sll $v0, $v0, 0x4
	addu $a2, $t1, $v0
	addiu $v0, $a2, 0x20
	lqc2 $vf4, 0x0($t4)
	lqc2 $vf5, 0x0($a1)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($v0)
	addiu $v1, $a2, 0x30
	addiu $v0, $a0, 0x20
	lqc2 $vf4, 0x0($v0)
	lqc2 $vf5, 0x0($a1)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($v1)
	addiu $v0, $a0, 0x30
	addiu $v1, $a2, 0x40
	lqc2 $vf4, 0x0($v0)
	lqc2 $vf5, 0x0($a1)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($v1)
	addiu $v0, $a0, 0x40
	addiu $v1, $a2, 0x50
	lqc2 $vf4, 0x0($v0)
	lqc2 $vf5, 0x0($a1)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($v1)
	lui $at, %hi(collision_moved_floor_buffer)
	lw $v0, %lo(collision_moved_floor_buffer)($at)
	addiu $v0, $v0, 0x1
	lui $at, %hi(collision_moved_floor_buffer)
	sw $v0, %lo(collision_moved_floor_buffer)($at)
	lbu $v0, 0x0($a0)
	beq $v0, $zero, .L001a08d4
	 nop
	b .L001a07f4
	 addiu $a0, $a0, 0x50
.L001a08d4:
	nop
	sll $v0, $t3, 0x2
	addu $v0, $v0, $t3
	sll $v0, $v0, 0x4
	addu $v0, $t1, $v0
	j collision_add_dynamic_floors
	 addiu $a0, $v0, 0x10
