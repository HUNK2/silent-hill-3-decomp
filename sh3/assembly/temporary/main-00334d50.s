/* FUN_00334d50, 212 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_00334d50
FUN_00334d50:
	addiu $sp, $sp, -0x40
	lui $at, %hi(D_01f6d3d4)
	sd $ra, 0x20($sp)
	sq $s1, 0x10($sp)
	sq $s0, 0x0($sp)
	lhu $v1, %lo(D_01f6d3d4)($at)
	beq $v1, $zero, .L00334e10
	 nop
	lui $at, %hi(D_01f6d3da)
	lbu $v1, 0x1d($a0)
	lbu $a1, %lo(D_01f6d3da)($at)
	beq $a1, $v1, .L00334d8c
	 nop
	b .L00334e14
	 ld $ra, 0x20($sp)
.L00334d8c:
	lbu $s1, 0x4($a0)
	lh $a0, 0x1e($a0)
	b .L00334dd8
	 daddu $s0, $zero, $zero
.L00334d9c:
	jal FUN_00270530
	 nop
	sll $v1, $s1, 0x4
	addiu $a0, $sp, 0x30
	addu $v1, $v0, $v1
	lqc2 $vf4, 0x0($v1)
	vftoi0.xyzw $vf4, $vf4
	sqc2 $vf4, 0x0($a0)
	lh $a0, 0x30($sp)
	lh $a1, 0x34($sp)
	lbu $a2, 0x3e($v0)
	jal FUN_00334ca0
	 daddu $a3, $s0, $zero
	lh $a0, 0x38($v0)
	addiu $s0, $s0, 0x1
.L00334dd8:
	bltz $a0, .L00334df4
	 nop
	lui $at, %hi(D_01f6d3d4)
	lhu $v1, %lo(D_01f6d3d4)($at)
	slt $v1, $s0, $v1
	bne $v1, $zero, .L00334d9c
	 nop
.L00334df4:
	nop
	lui $at, %hi(D_01f6d3c0)
	lbu $v1, %lo(D_01f6d3c0)($at)
	beq $v1, $zero, .L00334e10
	 nop
	jal FUN_00334c50
	 nop
.L00334e10:
	ld $ra, 0x20($sp)
.L00334e14:
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x40
