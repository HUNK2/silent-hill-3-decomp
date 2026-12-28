/* FUN_0011c130, 440 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_output_field_pair
mpeg_output_field_pair:
	addiu $sp, $sp, -0x80
	addiu $v0, $zero, 0x2
	sd $s6, 0x60($sp)
	sd $s5, 0x50($sp)
	daddu $s6, $zero, $zero
	sd $s2, 0x20($sp)
	daddu $s5, $a2, $zero
	sd $s1, 0x10($sp)
	sd $ra, 0x70($sp)
	daddu $s1, $a0, $zero
	sd $s4, 0x40($sp)
	sd $s3, 0x30($sp)
	sd $s0, 0x0($sp)
	lw $v1, 0x174($s1)
	bne $v1, $v0, .L0011c180
	 daddu $s2, $a1, $zero
	daddu $s3, $s2, $zero
	daddu $s4, $s5, $zero
	b .L0011c188
	 addiu $s6, $zero, 0x40
.L0011c180:
	daddu $s3, $s5, $zero
	daddu $s4, $s2, $zero
.L0011c188:
	lw $a3, 0x858($s1)
	daddu $a0, $s1, $zero
	daddu $a1, $s3, $zero
	addiu $s0, $zero, 0x1
	addiu $t0, $a3, 0x20
	addiu $a2, $a3, 0x10
	jal mpeg_set_output_time_stamp
	 addiu $a3, $a3, 0x18
	lw $a3, 0x858($s1)
	daddu $a0, $s1, $zero
	daddu $a1, $s4, $zero
	lw $v0, 0x10($a3)
	addiu $t0, $a3, 0x38
	addiu $a2, $a3, 0x28
	sd $s0, 0x88($s1)
	sw $v0, 0x80($s1)
	jal mpeg_set_output_time_stamp
	 addiu $a3, $a3, 0x30
	lw $a3, 0x858($s1)
	daddu $t0, $s6, $zero
	daddu $a0, $s1, $zero
	daddu $a1, $s2, $zero
	lw $v1, 0x28($a3)
	sd $s0, 0x88($s1)
	sw $v1, 0x80($s1)
	ld $v0, 0x20($a3)
	lw $a2, 0x5c($s3)
	or $v0, $v0, $t0
	ld $v1, 0x38($a3)
	sw $a2, 0xcc($s1)
	sd $v0, 0x20($a3)
	or $v1, $v1, $t0
	lw $a2, 0x60($s3)
	sd $v1, 0x38($a3)
	sw $a2, 0xd0($s1)
	lw $v0, 0x44($s3)
	sw $v0, 0xb4($s1)
	lw $v1, 0x48($s4)
	sw $v1, 0xb8($s1)
	lw $v0, 0x50($s3)
	sw $v0, 0xc0($s1)
	lw $v1, 0x54($s4)
	jal mpeg_check_image_buffer_size
	 sw $v1, 0xc4($s1)
	beq $v0, $zero, .L0011c2c0
	 addiu $v0, $zero, 0x1
	lw $v1, 0x28($s2)
	bne $v1, $v0, .L0011c2c4
	 ld $ra, 0x70($sp)
	lw $v0, 0x28($s5)
	bne $v0, $v1, .L0011c2c8
	 ld $s6, 0x60($sp)
	lw $v0, 0x10($s2)
	sll $v0, $v0, 0x1
	sw $v0, 0x10($s2)
	lw $v1, 0xb0($s1)
	beq $v1, $zero, .L0011c280
	 daddu $a0, $s1, $zero
	jal mpeg_convert_picture_to_rgb32
	 daddu $a1, $s2, $zero
	b .L0011c28c
	 lw $v0, 0x10($s2)
.L0011c280:
	jal mpeg_copy_picture_raw8
	 daddu $a1, $s2, $zero
	lw $v0, 0x10($s2)
.L0011c28c:
	daddu $a0, $s1, $zero
	ld $ra, 0x70($sp)
	sra $v0, $v0, 0x1
	ld $s6, 0x60($sp)
	sw $v0, 0x10($s2)
	ld $s5, 0x50($sp)
	ld $s4, 0x40($sp)
	ld $s3, 0x30($sp)
	ld $s2, 0x20($sp)
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	j FUN_0011be68
	 addiu $sp, $sp, 0x80
.L0011c2c0:
	ld $ra, 0x70($sp)
.L0011c2c4:
	ld $s6, 0x60($sp)
.L0011c2c8:
	ld $s5, 0x50($sp)
	ld $s4, 0x40($sp)
	ld $s3, 0x30($sp)
	ld $s2, 0x20($sp)
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x80
