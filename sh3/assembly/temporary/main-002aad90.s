/* FUN_002aad90, 344 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_002aad90
FUN_002aad90:
	addiu $sp, $sp, -0x20
	lui $v0, 0x40c0
	sd $ra, 0x10($sp)
	lui $at, %hi(D_01f63a18)
	sq $s0, 0x0($sp)
	mtc1 $v0, $f13
	sw $a0, %lo(D_01f63a18)($at)
	lui $a2, 0x4120
	lui $at, %hi(D_01f63a18)
	addiu $v1, $zero, 0x800
	lw $a0, %lo(D_01f63a18)($at)
	mtc1 $zero, $f12
	sw $a1, 0x0($a0)
	lui $at, %hi(D_01f63a18)
	lw $v0, %lo(D_01f63a18)($at)
	addiu $a0, $v0, 0xca4
	sw $zero, 0x70($v0)
	lui $at, %hi(D_01f63a18)
	daddu $s0, $a0, $zero
	lw $v0, %lo(D_01f63a18)($at)
	sw $a2, 0x74($v0)
	lui $at, %hi(D_01f63a18)
	lw $v0, %lo(D_01f63a18)($at)
	sw $s0, 0xc84($v0)
	lui $at, %hi(D_01f63a18)
	lw $v0, %lo(D_01f63a18)($at)
	sw $s0, 0xc88($v0)
	lui $at, %hi(D_01f63a18)
	lw $v0, %lo(D_01f63a18)($at)
	addu $s0, $a0, $v1
	jal FUN_002aa850
	 sw $v1, 0xc80($v0)
	jal FUN_002aa8a0
	 nop
	jal FUN_002aa820
	 nop
	jal FUN_002aa8c0
	 nop
	lui $v1, 0x4380
	lui $v0, 0xc380
	mtc1 $v1, $f14
	daddu $a0, $zero, $zero
	mtc1 $v0, $f12
	mtc1 $zero, $f16
	mov.s $f15, $f14
	jal FUN_002aaa40
	 mov.s $f13, $f12
	lui $v0, 0x4380
	addiu $a0, $zero, 0x1
	mtc1 $v0, $f14
	jal FUN_002aaa40
	 mov.s $f15, $f14
	lui $at, %hi(D_01f63a18)
	lui $a1, %hi(D_0039d7d8)
	lw $v0, %lo(D_01f63a18)($at)
	addiu $a1, $a1, %lo(D_0039d7d8)
	sw $zero, 0xc9c($v0)
	lui $at, %hi(D_01f63a18)
	lw $v0, %lo(D_01f63a18)($at)
	sw $zero, 0xc8c($v0)
	lui $at, %hi(D_01f63a18)
	lw $v0, %lo(D_01f63a18)($at)
	sw $zero, 0xca0($v0)
	lui $at, %hi(D_01f63a18)
	lw $v0, %lo(D_01f63a18)($at)
	jal FUN_002aa750
	 addiu $a0, $v0, 0x12c
	lui $at, %hi(D_01f63a18)
	lui $a1, %hi(D_0039d7e0)
	lw $v0, %lo(D_01f63a18)($at)
	addiu $a1, $a1, %lo(D_0039d7e0)
	jal FUN_002aa750
	 addiu $a0, $v0, 0x130
	lui $at, %hi(D_01f63a18)
	lui $a1, %hi(D_0039d7e8)
	lw $v0, %lo(D_01f63a18)($at)
	addiu $a1, $a1, %lo(D_0039d7e8)
	jal FUN_002aa750
	 addiu $a0, $v0, 0x134
	lui $at, %hi(D_01f63a18)
	lw $v1, %lo(D_01f63a18)($at)
	sw $s0, 0x4($v1)
	ld $ra, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x20
