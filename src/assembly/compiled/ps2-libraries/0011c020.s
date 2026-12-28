/* FUN_0011c020, 312 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
/* PART 0x0011be68 */
	.text
	.set noreorder
	.set noat
	.set nomacro
.L0011be68:
	lw $v0, 0x8($a0)
	addiu $v1, $zero, 0x2
	beq $v0, $v1, .L0011be88
	 addiu $v0, $zero, 0x1
	lw $v0, 0x118($a0)
	sw $v1, 0x8($a0)
	sw $v0, 0xac($a0)
	addiu $v0, $zero, 0x1
.L0011be88:
	jr $ra
	 sw $v0, 0x820($a0)
/* PART 0x0011c020 */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl mpeg_output_frame_picture
mpeg_output_frame_picture:
	addiu $sp, $sp, -0x30
	sd $s1, 0x10($sp)
	sd $s0, 0x0($sp)
	daddu $s1, $a1, $zero
	sd $ra, 0x20($sp)
	daddu $s0, $a0, $zero
	lw $a3, 0x858($s0)
	addiu $t0, $a3, 0x20
	addiu $a2, $a3, 0x10
	jal mpeg_set_output_time_stamp
	 addiu $a3, $a3, 0x18
	lw $a3, 0x858($s0)
	lui $a2, %hi(D_0034cf48)
	addiu $a2, $a2, %lo(D_0034cf48)
	daddu $a0, $s0, $zero
	ld $v0, 0x20($a3)
	daddu $a1, $s1, $zero
	lw $v1, 0x10($a3)
	dsll $v0, $v0, 0x1b
	dsra32 $v0, $v0, 0x0
	sw $v1, 0x80($s0)
	andi $v0, $v0, 0xf
	sll $v0, $v0, 0x2
	lw $v1, 0x5c($s1)
	addu $v0, $v0, $a2
	lwu $a2, 0x0($v0)
	sw $v1, 0xcc($s0)
	sd $a2, 0x88($s0)
	lw $v0, 0x60($s1)
	sw $v0, 0xd0($s0)
	lw $v1, 0x44($s1)
	sw $v1, 0xb4($s0)
	lw $v0, 0x48($s1)
	sw $v0, 0xb8($s0)
	lw $v1, 0x4c($s1)
	sw $v1, 0xbc($s0)
	lw $v0, 0x50($s1)
	sw $v0, 0xc0($s0)
	lw $v1, 0x54($s1)
	sw $v1, 0xc4($s0)
	lw $v0, 0x58($s1)
	jal mpeg_check_image_buffer_size
	 sw $v0, 0xc8($s0)
	beq $v0, $zero, .L0011c11c
	 addiu $v0, $zero, 0x1
	lw $v1, 0x28($s1)
	bne $v1, $v0, .L0011c120
	 ld $ra, 0x20($sp)
	lw $v0, 0xb0($s0)
	beq $v0, $zero, .L0011c0fc
	 daddu $a1, $s1, $zero
	jal mpeg_convert_picture_to_rgb32
	 daddu $a0, $s0, $zero
	b .L0011c108
	 daddu $a0, $s0, $zero
.L0011c0fc:
	jal mpeg_copy_picture_raw8
	 daddu $a0, $s0, $zero
	daddu $a0, $s0, $zero
.L0011c108:
	ld $ra, 0x20($sp)
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	j .L0011be68
	 addiu $sp, $sp, 0x30
.L0011c11c:
	ld $ra, 0x20($sp)
.L0011c120:
	ld $s1, 0x10($sp)
	ld $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x30
