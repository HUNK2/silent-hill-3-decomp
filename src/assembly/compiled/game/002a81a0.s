/* FUN_002a81a0, 952 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl title_password_input
title_password_input:
	addiu $sp, $sp, -0x40
	sd $ra, 0x20($sp)
	sq $s1, 0x10($sp)
	jal message_reset_style
	 sq $s0, 0x0($sp)
	jal message_set_centered
	 nop
	sb $zero, 0x35($sp)
	daddu $s0, $zero, $zero
	b .L002a8228
	 daddu $s1, $zero, $zero
.L002a81cc:
	addiu $a0, $sp, 0x34
	addiu $v0, $v0, 0x5b0
	addu $v0, $v0, $s0
	lb $v0, 0x0($v0)
	jal message_convert_text
	 sb $v0, 0x34($sp)
	daddu $a1, $v0, $zero
	jal message_set_slot_text
	 daddu $a0, $zero, $zero
	addiu $a0, $zero, 0x20
	addiu $a3, $zero, 0x80
	daddu $a1, $a0, $zero
	jal message_set_color
	 daddu $a2, $a0, $zero
	jal message_get_common_file
	 nop
	daddu $a0, $v0, $zero
	addiu $a2, $s1, 0x74
	addiu $a1, $zero, 0x47
	jal message_draw
	 addiu $a3, $zero, 0x40
	addiu $s1, $s1, 0x14
	addiu $s0, $s0, 0x1
.L002a8228:
	lui $at, %hi(title_password_entry_length)
	lbu $v0, %lo(title_password_entry_length)($at)
	slt $v0, $s0, $v0
	bne $v0, $zero, .L002a81cc
	 lui $v0, 0x1f6
	jal message_clear_centered
	 nop
	daddu $a0, $zero, $zero
	daddu $a1, $zero, $zero
	addiu $a2, $zero, 0x1
	jal pad_is_action_on_in_mode
	 addiu $a3, $zero, 0x2
	beq $v0, $zero, .L002a8268
	 addiu $a2, $zero, 0x1
	b .L002a8544
	 addiu $v0, $zero, 0x1
.L002a8268:
	daddu $a0, $zero, $zero
	daddu $a1, $zero, $zero
	jal pad_is_action_on_in_mode
	 daddu $a3, $a2, $zero
	bne $v0, $zero, .L002a8288
	 addiu $a0, $sp, 0x38
	b .L002a8544
	 daddu $v0, $zero, $zero
.L002a8288:
	jal cursor_get_position
	 addiu $a1, $sp, 0x3c
	daddu $s1, $zero, $zero
	daddu $s0, $zero, $zero
.L002a8298:
	lui $v1, %hi(D_00398190)
	lui $v0, 0x3fa0
	addiu $v1, $v1, %lo(D_00398190)
	addu $a1, $v1, $s0
	lhu $a0, 0x0($a1)
	mtc1 $v0, $f5
	lw $v1, 0x0($a1)
	lwc1 $f1, 0x38($sp)
	lui $v0, 0x41a0
	mtc1 $v0, $f4
	lwc1 $f0, 0x3c($sp)
	mul.s $f4, $f4, $f4
	andi $v0, $a0, 0xfff
	mtc1 $v0, $f2
	nop
	cvt.s.w $f2, $f2
	dsll32 $v0, $v1, 0x8
	dsrl32 $v0, $v0, 0x14
	mtc1 $v0, $f3
	nop
	sub.s $f1, $f1, $f2
	cvt.s.w $f3, $f3
	mul.s $f1, $f5, $f1
	sub.s $f0, $f0, $f3
	mul.s $f1, $f1, $f1
	mul.s $f0, $f0, $f0
	add.s $f0, $f1, $f0
	c.lt.s $f0, $f4
	nop
	bc1f .L002a8374
	 lui $at, %hi(title_password_entry_length)
	lbu $v0, %lo(title_password_entry_length)($at)
	slti $at, $v0, 0xf
	beq $at, $zero, .L002a8374
	 nop
	lbu $a2, 0x3($a1)
	andi $v1, $v0, 0xff
	lui $v0, 0x3f80
	lui $at, %hi(title_password_entry_length)
	mtc1 $v0, $f12
	addiu $a0, $zero, 0x2718
	mtc1 $zero, $f13
	lui $a1, %hi(title_password_entry_text)
	addiu $a1, $a1, %lo(title_password_entry_text)
	addu $v1, $a1, $v1
	sb $a2, 0x0($v1)
	lbu $v0, %lo(title_password_entry_length)($at)
	addiu $v0, $v0, 0x1
	lui $at, %hi(title_password_entry_length)
	sb $v0, %lo(title_password_entry_length)($at)
	lui $at, %hi(title_password_entry_length)
	lbu $v0, %lo(title_password_entry_length)($at)
	addu $v0, $a1, $v0
	jal sound_se_play
	 sb $zero, 0x0($v0)
.L002a8374:
	nop
	addiu $s1, $s1, 0x1
	slti $v0, $s1, 0x3f
	bne $v0, $zero, .L002a8298
	 addiu $s0, $s0, 0x4
	daddu $a3, $zero, $zero
	daddu $a2, $zero, $zero
	lwc1 $f3, 0x38($sp)
	lui $v0, 0x3fa0
	lwc1 $f1, 0x3c($sp)
	lui $a1, %hi(D_00398290)
	mtc1 $v0, $f2
	addiu $a1, $a1, %lo(D_00398290)
	lui $v1, 0x41f0
.L002a83ac:
	addu $v0, $a1, $a2
	lhu $a0, 0x0($v0)
	mtc1 $v1, $f5
	nop
	mul.s $f5, $f5, $f5
	lw $v0, 0x0($v0)
	andi $a0, $a0, 0xfff
	mtc1 $a0, $f0
	nop
	cvt.s.w $f0, $f0
	dsll32 $v0, $v0, 0x8
	dsrl32 $v0, $v0, 0x14
	mtc1 $v0, $f4
	sub.s $f0, $f3, $f0
	cvt.s.w $f4, $f4
	mul.s $f0, $f2, $f0
	sub.s $f4, $f1, $f4
	mul.s $f0, $f0, $f0
	mul.s $f4, $f4, $f4
	add.s $f0, $f0, $f4
	c.lt.s $f0, $f5
	nop
	bc1f .L002a852c
	 lui $v0, %hi(D_00398293)
	sll $v1, $a3, 0x2
	addiu $v0, $v0, %lo(D_00398293)
	addu $s0, $v0, $v1
	lbu $v0, 0x0($s0)
	bne $v0, $zero, .L002a84d0
	 nop
	jal title_password_find
	 nop
	lui $at, %hi(title_password_entry_length)
	bltz $v0, .L002a84bc
	 sb $zero, %lo(title_password_entry_length)($at)
	sll $s1, $v0, 0x2
	lui $v0, %hi(D_003982a0)
	addiu $v0, $v0, %lo(D_003982a0)
	addu $s0, $v0, $s1
	jal game_data_set_costume
	 lbu $a0, 0x0($s0)
	jal game_data_has_costume
	 lh $a0, 0x0($s0)
	beq $v0, $zero, .L002a8470
	 nop
	addiu $v0, $zero, 0x45
	lui $at, %hi(title_password_result_message)
	b .L002a84ac
	 sh $v0, %lo(title_password_result_message)($at)
.L002a8470:
	jal game_data_unlock_costume
	 lh $a0, 0x0($s0)
	lui $v1, %hi(D_003982a2)
	lui $v0, 0x3f80
	addiu $v1, $v1, %lo(D_003982a2)
	lui $at, %hi(title_password_result_message)
	addu $v1, $v1, $s1
	addiu $a0, $zero, 0x2719
	lh $v1, 0x0($v1)
	mtc1 $v0, $f12
	mtc1 $zero, $f13
	jal sound_se_play
	 sh $v1, %lo(title_password_result_message)($at)
	jal global_flag_set
	 addiu $a0, $zero, 0xe
.L002a84ac:
	jal message_reset_style
	 nop
	b .L002a8544
	 addiu $v0, $zero, 0x1
.L002a84bc:
	lui $v0, 0x3f80
	mtc1 $v0, $f12
	mtc1 $zero, $f13
	jal sound_se_play
	 addiu $a0, $zero, 0x271a
.L002a84d0:
	lbu $v1, 0x0($s0)
	addiu $v0, $zero, 0xff
	bne $v1, $v0, .L002a853c
	 lui $at, %hi(title_password_entry_length)
	lbu $v0, %lo(title_password_entry_length)($at)
	beq $v0, $zero, .L002a853c
	 lui $v0, 0x3f80
	mtc1 $v0, $f12
	mtc1 $zero, $f13
	jal sound_se_play
	 addiu $a0, $zero, 0x2718
	lui $at, %hi(title_password_entry_length)
	lui $v0, %hi(title_password_entry_text)
	lbu $v1, %lo(title_password_entry_length)($at)
	addiu $v0, $v0, %lo(title_password_entry_text)
	addiu $v1, $v1, -0x1
	lui $at, %hi(title_password_entry_length)
	sb $v1, %lo(title_password_entry_length)($at)
	lui $at, %hi(title_password_entry_length)
	lbu $v1, %lo(title_password_entry_length)($at)
	addu $v0, $v0, $v1
	b .L002a853c
	 sb $zero, 0x0($v0)
.L002a852c:
	addiu $a3, $a3, 0x1
	slti $v0, $a3, 0x2
	bne $v0, $zero, .L002a83ac
	 addiu $a2, $a2, 0x4
.L002a853c:
	nop
	daddu $v0, $zero, $zero
.L002a8544:
	ld $ra, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x40
