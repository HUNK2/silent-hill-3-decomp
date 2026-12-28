/* FUN_001a08f0, 256 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
/* PART 0x001a0790 */
	.text
	.set noreorder
	.set noat
	.set nomacro
.L001a0790:
	lui $at, %hi(collision_dynamic_extra_write_bank)
	lui $a1, %hi(collision_dynamic_extra_lists)
	lw $a3, %lo(collision_dynamic_extra_write_bank)($at)
	lui $v1, %hi(D_01d90ce4)
	addiu $a1, $a1, %lo(collision_dynamic_extra_lists)
	addiu $v1, $v1, %lo(D_01d90ce4)
	sll $a2, $a3, 0x4
	addu $a2, $a2, $a3
	sll $a2, $a2, 0x2
	addu $a3, $a1, $a2
	addu $v1, $v1, $a2
	lw $a1, 0x0($a3)
	sll $a1, $a1, 0x2
	addu $v1, $a1, $v1
	sw $a0, 0x0($v1)
	lw $v1, 0x0($a3)
	addiu $v1, $v1, 0x1
	jr $ra
	 sw $v1, 0x0($a3)
/* PART 0x001a08f0 */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl collision_add_moved_dynamic_extra
collision_add_moved_dynamic_extra:
	b .L001a098c
	 daddu $v1, $a1, $zero
.L001a08f8:
	sb $v0, 0x0($v1)
	addiu $a3, $a0, 0x10
	lbu $v0, 0x1($a0)
	addiu $t0, $v1, 0x10
	sb $v0, 0x1($v1)
	lhu $v0, 0x2($a0)
	sh $v0, 0x2($v1)
	lw $v0, 0x4($a0)
	sw $v0, 0x4($v1)
	lw $v0, 0x8($a0)
	sw $v0, 0x8($v1)
	lw $v0, 0xc($a0)
	sw $v0, 0xc($v1)
	lqc2 $vf4, 0x0($a3)
	lqc2 $vf5, 0x0($a2)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($t0)
	addiu $v0, $a0, 0x20
	addiu $a3, $v1, 0x20
	lqc2 $vf4, 0x0($v0)
	lqc2 $vf5, 0x0($a2)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a3)
	addiu $v0, $a0, 0x30
	addiu $a3, $v1, 0x30
	lqc2 $vf4, 0x0($v0)
	lqc2 $vf5, 0x0($a2)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a3)
	addiu $v0, $a0, 0x40
	addiu $a3, $v1, 0x40
	lqc2 $vf4, 0x0($v0)
	lqc2 $vf5, 0x0($a2)
	vadd.xyzw $vf4, $vf4, $vf5
	sqc2 $vf4, 0x0($a3)
	addiu $a0, $a0, 0x50
	addiu $v1, $v1, 0x50
.L001a098c:
	nop
	lbu $v0, 0x0($a0)
	bne $v0, $zero, .L001a08f8
	 nop
	j .L001a0790
	 daddu $a0, $a1, $zero
