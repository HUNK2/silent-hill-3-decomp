/* FUN_00169220, 852 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl character_place_requested
character_place_requested:
	addiu $sp, $sp, -0x8b0
	lui $at, %hi(character_placement_was_requested)
	sd $ra, 0x40($sp)
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	sq $s0, 0x0($sp)
	lbu $v1, %lo(character_placement_was_requested)($at)
	beq $v1, $zero, .L00169558
	 lui $at, %hi(character_placement_was_requested)
	addiu $a0, $sp, 0x50
	jal character_list_all
	 sb $zero, %lo(character_placement_was_requested)($at)
	daddu $s0, $zero, $zero
	daddu $s1, $zero, $zero
.L0016925c:
	addu $v0, $s1, $sp
	addiu $s2, $v0, 0x50
	lhu $a0, 0x4($s2)
	beq $a0, $zero, .L00169300
	 addiu $s3, $s2, 0x4
	andi $a1, $a0, 0xffff
	addiu $v0, $zero, 0x10
	sra $v1, $a1, 0x8
	beq $v1, $v0, .L001692f4
	 addiu $v0, $zero, 0x7
	beq $v1, $v0, .L001692f4
	 nop
	addiu $v0, $zero, 0x5
	beq $v1, $v0, .L001692f4
	 addiu $v0, $zero, 0x4
	beq $v1, $v0, .L001692f4
	 nop
	addiu $v0, $zero, 0x1
	beq $v1, $v0, .L001692e0
	 addiu $v0, $zero, 0x2
	beq $v1, $v0, .L001692bc
	 nop
	b .L00169300
	 nop
.L001692bc:
	nop
	lw $a0, 0x0($s2)
	jal character_set_visible
	 daddu $a1, $zero, $zero
	lhu $a1, 0x6($s2)
	jal enemy_suspend
	 lhu $a0, 0x0($s3)
	b .L00169300
	 nop
.L001692e0:
	addiu $v0, $zero, 0x100
	beq $a1, $v0, .L00169300
	 addiu $v0, $zero, 0x180
	beq $a1, $v0, .L00169300
	 nop
.L001692f4:
	nop
	jal character_delete
	 lhu $a1, 0x6($s2)
.L00169300:
	addiu $s0, $s0, 0x1
	slti $v0, $s0, 0x20
	bne $v0, $zero, .L0016925c
	 addiu $s1, $s1, 0x40
	jal enemy_reset_shared_signals
	 nop
	jal global_flag_is_set
	 addiu $a0, $zero, 0xb
	beq $v0, $zero, .L00169338
	 nop
	jal event_get_death_scene_placement
	 nop
	b .L00169348
	 daddu $s0, $v0, $zero
.L00169338:
	jal event_get_stage_table
	 nop
	lw $s0, 0x10($v0)
	nop
.L00169348:
	jal player_get_position
	 addiu $a0, $sp, 0x850
	b .L0016953c
	 nop
.L00169358:
	jal character_placement_can_spawn
	 daddu $a0, $s0, $zero
	beq $v0, $zero, .L00169534
	 daddu $a0, $s0, $zero
	jal character_placement_is_near_player
	 nop
	beq $v0, $zero, .L00169534
	 nop
	lh $a1, 0x2($s0)
	jal character_find
	 lh $a0, 0x0($s0)
	daddu $s1, $v0, $zero
	beq $s1, $zero, .L00169448
	 nop
	lhu $a1, 0x0($s0)
	lhu $a2, 0x2($s0)
	jal character_get_position
	 addiu $a0, $sp, 0x860
	lwc1 $f3, 0x850($sp)
	lui $v0, 0x443b
	lwc1 $f2, 0x860($sp)
	ori $v0, $v0, 0x8000
	lwc1 $f1, 0x854($sp)
	lwc1 $f0, 0x864($sp)
	lwc1 $f5, 0x858($sp)
	lwc1 $f4, 0x868($sp)
	mtc1 $v0, $f6
	sub.s $f2, $f3, $f2
	sub.s $f0, $f1, $f0
	sub.s $f4, $f5, $f4
	mul.s $f2, $f2, $f2
	mul.s $f0, $f0, $f0
	add.s $f0, $f2, $f0
	mul.s $f4, $f4, $f4
	add.s $f0, $f4, $f0
	mul.s $f6, $f6, $f6
	c.lt.s $f0, $f6
	nop
	bc1f .L00169430
	 nop
	lhu $a1, 0x2($s0)
	jal battle_get_character_health
	 lhu $a0, 0x0($s0)
	mtc1 $zero, $f1
	nop
	c.le.s $f0, $f1
	nop
	bc1t .L00169430
	 nop
	lhu $a1, 0x2($s0)
	jal character_delete
	 lhu $a0, 0x0($s0)
	b .L00169448
	 daddu $s1, $zero, $zero
.L00169430:
	daddu $a0, $s1, $zero
	jal character_set_visible
	 addiu $a1, $zero, 0x1
	lh $a1, 0x2($s0)
	jal enemy_resume
	 lh $a0, 0x0($s0)
.L00169448:
	bne $s1, $zero, .L001694e8
	 addiu $a0, $sp, 0x870
	jal memory_clear
	 addiu $a1, $zero, 0x40
	lh $a1, 0x0($s0)
	lui $v0, 0x40c9
	ori $v1, $v0, 0xfdb
	addiu $a0, $sp, 0x870
	lui $v0, 0x4580
	mtc1 $v0, $f0
	mtc1 $v1, $f1
	sh $a1, 0x874($sp)
	lh $v0, 0x2($s0)
	sh $v0, 0x876($sp)
	lwc1 $f2, 0x4($s0)
	cvt.s.w $f2, $f2
	swc1 $f2, 0x880($sp)
	lh $v0, 0xc($s0)
	mtc1 $v0, $f2
	nop
	cvt.s.w $f2, $f2
	swc1 $f2, 0x884($sp)
	lwc1 $f2, 0x8($s0)
	cvt.s.w $f2, $f2
	swc1 $f2, 0x888($sp)
	lh $v0, 0xe($s0)
	mtc1 $v0, $f2
	nop
	cvt.s.w $f2, $f2
	mul.s $f1, $f1, $f2
	div.s $f0, $f1, $f0
	swc1 $f0, 0x894($sp)
	lh $v0, 0x10($s0)
	sw $v0, 0x8a0($sp)
	lh $v0, 0x16($s0)
	jal character_spawn
	 sw $v0, 0x8a4($sp)
	lh $a1, 0x2($s0)
	jal enemy_resume
	 lh $a0, 0x0($s0)
.L001694e8:
	lh $a0, 0x0($s0)
	addiu $v1, $zero, 0x2
	sra $a1, $a0, 0x8
	bne $a1, $v1, .L00169534
	 nop
	jal character_find
	 lh $a1, 0x2($s0)
	lhu $a1, 0x0($s0)
	daddu $s1, $v0, $zero
	lhu $a2, 0x2($s0)
	jal character_get_position
	 addiu $a0, $sp, 0x860
	lw $v1, 0x1c0($s1)
	andi $v1, $v1, 0x6
	beq $v1, $zero, .L00169534
	 daddu $a1, $s1, $zero
	addiu $a0, $sp, 0x860
	jal effect_request_blood_pool
	 addiu $a2, $zero, 0x1
.L00169534:
	nop
	addiu $s0, $s0, 0x18
.L0016953c:
	nop
	beq $s0, $zero, .L00169554
	 nop
	lh $v1, 0x0($s0)
	bne $v1, $zero, .L00169358
	 nop
.L00169554:
	nop
.L00169558:
	ld $ra, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x8b0
