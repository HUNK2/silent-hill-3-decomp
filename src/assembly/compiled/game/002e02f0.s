/* FUN_002e02f0, 140 bytes.
   Kept as assembly: compiled code without an exact C source yet.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mry_action_idle
mry_action_idle:
	addiu $sp, $sp, -48
	addiu $a2, $zero, 1
	sd $ra, 32($sp)
	sq $s1, 16($sp)
	sq $s0, 0($sp)
	lhu $v1, 348($a0)
	lw $s0, 4($a0)
	beq $v1, $a2, .L002e0344
	daddu $s1, $a0, $zero
	beqz $v1, .L002e0324
	addiu $a1, $zero, 5193
	b .L002e0360
	daddu $a0, $s1, $zero
.L002e0324:
	jal mry_play_animation
	nop
	lw $a0, 4($s1)
	jal enemy_set_flags
	addiu $a1, $zero, 2
	lhu $v0, 348($s1)
	addiu $v0, $v0, 1
	sh $v0, 348($s1)
.L002e0344:
	daddu $a0, $s0, $zero
	jal character_set_animation_speed
	addiu $a1, $zero, -512
	lhu $v1, 348($s1)
	addiu $v1, $v1, 1
	sh $v1, 348($s1)
	daddu $a0, $s1, $zero
.L002e0360:
	jal mry_action_common_empty
	nop
	ld $ra, 32($sp)
	lq $s1, 16($sp)
	lq $s0, 0($sp)
	jr $ra
	addiu $sp, $sp, 48
