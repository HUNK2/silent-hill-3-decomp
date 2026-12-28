/* FUN_0025a470, 268 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl noise_layer_build_packets
noise_layer_build_packets:
	addiu $sp, $sp, -0x40
	daddu $v0, $a2, $zero
	sd $ra, 0x20($sp)
	sq $s1, 0x10($sp)
	sq $s0, 0x0($sp)
	daddu $s1, $a0, $zero
	sw $a3, 0x30($sp)
	lbu $v1, 0x0($a0)
	beq $v1, $zero, .L0025a564
	 daddu $s0, $a1, $zero
	lhu $a0, 0x32($v0)
	addiu $v1, $zero, 0x13
	dsll32 $a0, $a0, 0x16
	dsrl32 $a0, $a0, 0x1a
	andi $a0, $a0, 0x13
	bne $a0, $v1, .L0025a51c
	 nop
	lbu $a2, 0x4($v0)
	lui $v1, %hi(noise_color_ramp_table)
	lw $a1, 0xc($v0)
	addiu $v1, $v1, %lo(noise_color_ramp_table)
	sll $a0, $a2, 0x3
	addu $a0, $a0, $a2
	sll $a0, $a0, 0x1
	addu $a0, $a0, $a2
	sll $a0, $a0, 0x2
	jal noise_layer_build_color_ramp
	 addu $a0, $v1, $a0
	daddu $a0, $v0, $zero
	jal noise_layer_upload_texture
	 addiu $a1, $sp, 0x30
	lbu $v1, 0x2($s1)
	beq $v1, $zero, .L0025a564
	 nop
	lbu $a0, 0x5($v0)
	addiu $v1, $zero, 0x4
	beq $a0, $v1, .L0025a564
	 daddu $a0, $s0, $zero
	daddu $a1, $v0, $zero
	jal noise_layer_draw_to_target
	 addiu $a2, $sp, 0x30
	b .L0025a568
	 lw $v0, 0x30($sp)
.L0025a51c:
	lbu $a0, 0x4($s1)
	lbu $v1, 0x4($v0)
	beq $a0, $v1, .L0025a550
	 nop
	beq $v1, $zero, .L0025a544
	 nop
	lui $v1, %hi(D_00393bf0)
	addiu $v1, $v1, %lo(D_00393bf0)
	b .L0025a550
	 sw $v1, 0xc($v0)
.L0025a544:
	lui $v1, %hi(noise_first_layer_palette)
	addiu $v1, $v1, %lo(noise_first_layer_palette)
	sw $v1, 0xc($v0)
.L0025a550:
	lbu $v1, 0x2($s1)
	beq $v1, $zero, .L0025a564
	 daddu $a0, $v0, $zero
	jal noise_layer_upload_texture
	 addiu $a1, $sp, 0x30
.L0025a564:
	lw $v0, 0x30($sp)
.L0025a568:
	ld $ra, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x40
