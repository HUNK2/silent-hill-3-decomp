/* FUN_002aad90, 344 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl item_menu_init
item_menu_init:
	addiu $sp, $sp, -0x20
	lui $v0, 0x40c0
	sd $ra, 0x10($sp)
	lui $at, %hi(item_menu_state)
	sq $s0, 0x0($sp)
	mtc1 $v0, $f13
	sw $a0, %lo(item_menu_state)($at)
	lui $a2, 0x4120
	lui $at, %hi(item_menu_state)
	addiu $v1, $zero, 0x800
	lw $a0, %lo(item_menu_state)($at)
	mtc1 $zero, $f12
	sw $a1, 0x0($a0)
	lui $at, %hi(item_menu_state)
	lw $v0, %lo(item_menu_state)($at)
	addiu $a0, $v0, 0xca4
	sw $zero, 0x70($v0)
	lui $at, %hi(item_menu_state)
	daddu $s0, $a0, $zero
	lw $v0, %lo(item_menu_state)($at)
	sw $a2, 0x74($v0)
	lui $at, %hi(item_menu_state)
	lw $v0, %lo(item_menu_state)($at)
	sw $s0, 0xc84($v0)
	lui $at, %hi(item_menu_state)
	lw $v0, %lo(item_menu_state)($at)
	sw $s0, 0xc88($v0)
	lui $at, %hi(item_menu_state)
	lw $v0, %lo(item_menu_state)($at)
	addu $s0, $a0, $v1
	jal item_menu_start_transition
	 sw $v1, 0xc80($v0)
	jal item_menu_set_arrow_phase
	 nop
	jal item_menu_clear_notice
	 nop
	jal item_menu_set_text_fade
	 nop
	lui $v1, 0x4380
	lui $v0, 0xc380
	mtc1 $v1, $f14
	daddu $a0, $zero, $zero
	mtc1 $v0, $f12
	mtc1 $zero, $f16
	mov.s $f15, $f14
	jal item_menu_set_cursor_target
	 mov.s $f13, $f12
	lui $v0, 0x4380
	addiu $a0, $zero, 0x1
	mtc1 $v0, $f14
	jal item_menu_set_cursor_target
	 mov.s $f15, $f14
	lui $at, %hi(item_menu_state)
	lui $a1, %hi(D_0039d7d8)
	lw $v0, %lo(item_menu_state)($at)
	addiu $a1, $a1, %lo(D_0039d7d8)
	sw $zero, 0xc9c($v0)
	lui $at, %hi(item_menu_state)
	lw $v0, %lo(item_menu_state)($at)
	sw $zero, 0xc8c($v0)
	lui $at, %hi(item_menu_state)
	lw $v0, %lo(item_menu_state)($at)
	sw $zero, 0xca0($v0)
	lui $at, %hi(item_menu_state)
	lw $v0, %lo(item_menu_state)($at)
	jal item_menu_convert_text
	 addiu $a0, $v0, 0x12c
	lui $at, %hi(item_menu_state)
	lui $a1, %hi(D_0039d7e0)
	lw $v0, %lo(item_menu_state)($at)
	addiu $a1, $a1, %lo(D_0039d7e0)
	jal item_menu_convert_text
	 addiu $a0, $v0, 0x130
	lui $at, %hi(item_menu_state)
	lui $a1, %hi(D_0039d7e8)
	lw $v0, %lo(item_menu_state)($at)
	addiu $a1, $a1, %lo(D_0039d7e8)
	jal item_menu_convert_text
	 addiu $a0, $v0, 0x134
	lui $at, %hi(item_menu_state)
	lw $v1, %lo(item_menu_state)($at)
	sw $s0, 0x4($v1)
	ld $ra, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x20
