/* FUN_00177d90, 260 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl shadow_rules_is_merged_mode
shadow_rules_is_merged_mode:
	addiu $sp, $sp, -0x30
	sd $ra, 0x10($sp)
	jal cutscene_get_id
	 sq $s0, 0x0($sp)
	daddu $s0, $v0, $zero
	addiu $a0, $sp, 0x28
	jal shadow_get_stage_and_room
	 addiu $a1, $sp, 0x2c
	beq $s0, $zero, .L00177de4
	 nop
	addiu $v0, $zero, 0xb
	beq $s0, $v0, .L00177ddc
	 addiu $v0, $zero, 0x1
	addiu $v0, $zero, 0x3
	beq $s0, $v0, .L00177dd8
	 nop
	b .L00177e90
	 daddu $v0, $zero, $zero
.L00177dd8:
	addiu $v0, $zero, 0x1
.L00177ddc:
	b .L00177e94
	 ld $ra, 0x10($sp)
.L00177de4:
	lw $v1, 0x28($sp)
	addiu $v0, $zero, 0x13
	beq $v1, $v0, .L00177e68
	 nop
	addiu $v0, $zero, 0x2
	beq $v1, $v0, .L00177e2c
	 nop
	addiu $v0, $zero, 0x1
	beq $v1, $v0, .L00177e14
	 nop
	b .L00177e8c
	 nop
.L00177e14:
	lw $a0, 0x2c($sp)
	addiu $v1, $zero, 0xdf
	beq $a0, $v1, .L00177e90
	 nop
	b .L00177e8c
	 nop
.L00177e2c:
	lw $v1, 0x2c($sp)
	addiu $v0, $zero, 0x22
	beq $v1, $v0, .L00177e60
	 addiu $v0, $zero, 0x1
	addiu $v0, $zero, 0x12
	beq $v1, $v0, .L00177e54
	 addiu $v0, $zero, 0x1
	b .L00177e8c
	 nop
	addiu $v0, $zero, 0x1
.L00177e54:
	b .L00177e90
	 nop
	addiu $v0, $zero, 0x1
.L00177e60:
	b .L00177e90
	 nop
.L00177e68:
	lw $v1, 0x2c($sp)
	addiu $v0, $zero, 0x1e
	beq $v1, $v0, .L00177e84
	 addiu $v0, $zero, 0x1
	b .L00177e8c
	 nop
	addiu $v0, $zero, 0x1
.L00177e84:
	b .L00177e90
	 nop
.L00177e8c:
	daddu $v0, $zero, $zero
.L00177e90:
	ld $ra, 0x10($sp)
.L00177e94:
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x30
