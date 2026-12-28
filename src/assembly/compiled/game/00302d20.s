/* FUN_00302d20, 3040 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl movie_scroll_text_draw
movie_scroll_text_draw:
	addiu $sp, $sp, -0xe0
	lui $at, %hi(movie_scroll_text_offset)
	sd $ra, 0x70($sp)
	mtc1 $zero, $f0
	sq $s6, 0x60($sp)
	sq $s5, 0x50($sp)
	sq $s4, 0x40($sp)
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	sq $s0, 0x0($sp)
	lwc1 $f2, %lo(movie_scroll_text_offset)($at)
	lui $at, %hi(movie_scroll_text_next_line_distance)
	lwc1 $f1, %lo(movie_scroll_text_next_line_distance)($at)
	sub.s $f2, $f2, $f12
	lui $at, %hi(movie_scroll_text_offset)
	swc1 $f2, %lo(movie_scroll_text_offset)($at)
	mov.s $f2, $f2
	lui $at, %hi(movie_scroll_text_next_line_distance)
	cvt.w.s $f2, $f2
	sub.s $f1, $f1, $f12
	swc1 $f1, %lo(movie_scroll_text_next_line_distance)($at)
	mov.s $f1, $f1
	mfc1 $v0, $f2
	c.le.s $f1, $f0
	dsll32 $s6, $v0, 0x10
	bc1f .L0030300c
	 dsra32 $s6, $s6, 0x10
	lui $at, %hi(movie_scroll_text_next_line)
	lh $a1, %lo(movie_scroll_text_next_line)($at)
	lui $at, %hi(movie_scroll_text_message_file)
	lw $v0, %lo(movie_scroll_text_message_file)($at)
	lhu $v0, 0x0($v0)
	slt $at, $a1, $v0
	beq $at, $zero, .L0030300c
	 nop
	lui $at, %hi(movie_scroll_text_shown_line_count)
	lui $v0, %hi(movie_scroll_text_message_file)
	lh $a0, %lo(movie_scroll_text_shown_line_count)($at)
	addiu $v0, $v0, %lo(movie_scroll_text_message_file)
	sll $v1, $a0, 0x1
	addu $v1, $v1, $a0
	sll $v1, $v1, 0x2
	addu $v0, $v0, $v1
	bne $a1, $zero, .L00302de4
	 addiu $s0, $v0, 0x14
	addiu $v0, $zero, 0x200
	b .L00302df8
	 sh $v0, 0x0($s0)
.L00302de4:
	lh $v1, -0xc($s0)
	lh $v0, -0x8($s0)
	addu $v0, $v1, $v0
	addiu $v0, $v0, 0x2
	sh $v0, 0x0($s0)
.L00302df8:
	lui $at, %hi(movie_scroll_text_next_line)
	lhu $a1, %lo(movie_scroll_text_next_line)($at)
	lui $at, %hi(movie_scroll_text_message_file)
	jal message_get_entry
	 lw $a0, %lo(movie_scroll_text_message_file)($at)
	lhu $a1, 0x0($v0)
	ori $v1, $zero, 0xffe0
	andi $a0, $a1, 0xfff0
	bne $a0, $v1, .L00302ed8
	 andi $a0, $a1, 0xfe00
	andi $v1, $a1, 0xf
	daddu $t0, $zero, $zero
	sw $v1, 0x8($s0)
	lhu $a0, 0x0($v0)
	lui $v1, %hi(D_01f6a56c)
	addiu $v1, $v1, %lo(D_01f6a56c)
	andi $a0, $a0, 0xf
	addiu $v0, $v0, 0x2
	sll $a0, $a0, 0x4
	addu $v1, $v1, $a0
	lh $v1, 0x0($v1)
	sh $v1, 0x2($s0)
	ori $a0, $zero, 0xfd00
	ori $a1, $zero, 0xfc00
	ori $a2, $zero, 0xf800
.L00302e5c:
	lhu $a3, 0x0($v0)
	andi $v1, $a3, 0xfe00
	bne $v1, $a2, .L00302e80
	 andi $v1, $a3, 0x1ff
	addiu $v0, $v0, 0x2
	addu $v1, $t0, $v1
	dsll32 $t0, $v1, 0x10
	b .L00302e5c
	 dsra32 $t0, $t0, 0x10
.L00302e80:
	andi $v1, $a3, 0xff00
	bne $v1, $a1, .L00302ea4
	 nop
	andi $v1, $a3, 0xff
	addiu $v0, $v0, 0x2
	subu $v1, $t0, $v1
	dsll32 $t0, $v1, 0x10
	b .L00302e5c
	 dsra32 $t0, $t0, 0x10
.L00302ea4:
	nop
	bne $v1, $a0, .L00302ec8
	 nop
	andi $v1, $a3, 0xff
	addiu $v0, $v0, 0x2
	addu $v1, $t0, $v1
	dsll32 $t0, $v1, 0x10
	b .L00302e5c
	 dsra32 $t0, $t0, 0x10
.L00302ec8:
	lh $v0, 0x2($s0)
	addu $v0, $v0, $t0
	b .L00302fbc
	 sh $v0, 0x4($s0)
.L00302ed8:
	ori $v1, $zero, 0xf800
	bne $a0, $v1, .L00302f20
	 ori $v1, $zero, 0x8000
	andi $v1, $a1, 0x1ff
	lui $at, %hi(movie_scroll_text_next_line_distance)
	mtc1 $v1, $f1
	lwc1 $f0, %lo(movie_scroll_text_next_line_distance)($at)
	cvt.s.w $f1, $f1
	lui $at, %hi(movie_scroll_text_next_line_distance)
	add.s $f0, $f0, $f1
	swc1 $f0, %lo(movie_scroll_text_next_line_distance)($at)
	lh $a0, 0x0($v0)
	lh $v1, 0x0($s0)
	andi $a0, $a0, 0x1ff
	addiu $v0, $v0, 0x2
	addu $v1, $v1, $a0
	b .L00302f90
	 sh $v1, 0x0($s0)
.L00302f20:
	bne $a1, $v1, .L00302f90
	 nop
	lbu $a1, 0x2($v0)
	addiu $v1, $zero, 0x7c
	sra $a0, $a1, 0x1
	bne $a0, $v1, .L00302f90
	 addiu $a2, $v0, 0x2
	lbu $a0, 0x3($v0)
	andi $v1, $a1, 0x1
	sll $v1, $v1, 0x8
	lui $at, %hi(movie_scroll_text_next_line_distance)
	lwc1 $f0, %lo(movie_scroll_text_next_line_distance)($at)
	addu $v1, $a0, $v1
	mtc1 $v1, $f1
	lui $at, %hi(movie_scroll_text_next_line_distance)
	cvt.s.w $f1, $f1
	add.s $f0, $f0, $f1
	swc1 $f0, %lo(movie_scroll_text_next_line_distance)($at)
	lbu $a1, 0x0($a2)
	lbu $a0, 0x3($v0)
	lh $v1, 0x0($s0)
	andi $a1, $a1, 0x1
	dsll32 $a1, $a1, 0x10
	dsra32 $a1, $a1, 0x10
	sll $a1, $a1, 0x8
	addu $a0, $a0, $a1
	addu $v1, $v1, $a0
	sh $v1, 0x0($s0)
.L00302f90:
	sw $v0, 0x8($s0)
	daddu $a0, $v0, $zero
	lh $a2, 0x0($s0)
	addiu $a1, $zero, 0x100
	addiu $a3, $zero, 0x1
	jal message_draw_aligned_string
	 daddu $t0, $zero, $zero
	lui $at, %hi(D_01d2f06e)
	lhu $v0, %lo(D_01d2f06e)($at)
	sh $v0, 0x2($s0)
	sh $v0, 0x4($s0)
.L00302fbc:
	lui $at, %hi(movie_scroll_text_next_line)
	lh $v1, %lo(movie_scroll_text_next_line)($at)
	lui $at, %hi(movie_scroll_text_shown_line_count)
	addiu $v1, $v1, 0x1
	lh $v0, %lo(movie_scroll_text_shown_line_count)($at)
	lui $at, %hi(movie_scroll_text_next_line_distance)
	addiu $v0, $v0, 0x1
	lwc1 $f0, %lo(movie_scroll_text_next_line_distance)($at)
	lui $at, %hi(movie_scroll_text_next_line)
	sh $v1, %lo(movie_scroll_text_next_line)($at)
	lui $at, %hi(movie_scroll_text_shown_line_count)
	sh $v0, %lo(movie_scroll_text_shown_line_count)($at)
	lh $v0, 0x4($s0)
	lui $at, %hi(movie_scroll_text_next_line_distance)
	addiu $v0, $v0, 0x2
	mtc1 $v0, $f1
	nop
	cvt.s.w $f1, $f1
	add.s $f0, $f0, $f1
	swc1 $f0, %lo(movie_scroll_text_next_line_distance)($at)
.L0030300c:
	lui $at, %hi(D_01f6a4a4)
	dsll32 $v0, $s6, 0x10
	lh $a0, %lo(D_01f6a4a4)($at)
	dsra32 $v0, $v0, 0x10
	lui $at, %hi(D_01f6a4a6)
	lh $v1, %lo(D_01f6a4a6)($at)
	addu $v1, $a0, $v1
	addu $v0, $v0, $v1
	bgtz $v0, .L00303174
	 daddu $s0, $zero, $zero
	addiu $v0, $v1, -0x200
	lui $at, %hi(movie_scroll_text_finished_line_count)
	lh $v1, %lo(movie_scroll_text_finished_line_count)($at)
	dsll32 $s2, $v0, 0x10
	lui $s1, %hi(D_01f6a4a4)
	dsra32 $s2, $s2, 0x10
	addiu $s1, $s1, %lo(D_01f6a4a4)
	lui $at, %hi(movie_scroll_text_shown_line_count)
	addiu $v1, $v1, 0x1
	lh $v0, %lo(movie_scroll_text_shown_line_count)($at)
	lui $at, %hi(movie_scroll_text_finished_line_count)
	addiu $v0, $v0, -0x1
	sh $v1, %lo(movie_scroll_text_finished_line_count)($at)
	lui $at, %hi(movie_scroll_text_shown_line_count)
	jal message_reset_style
	 sh $v0, %lo(movie_scroll_text_shown_line_count)($at)
	jal global_flag_is_set
	 addiu $a0, $zero, 0x10
	beq $v0, $zero, .L00303094
	 nop
	addiu $v0, $zero, 0x25
	lui $at, %hi(message_clip_margin)
	b .L003030a0
	 sh $v0, %lo(message_clip_margin)($at)
.L00303094:
	addiu $v0, $zero, 0x40
	lui $at, %hi(message_clip_margin)
	sh $v0, %lo(message_clip_margin)($at)
.L003030a0:
	addiu $a0, $zero, 0x280
	daddu $a1, $zero, $zero
	jal message_set_buffers
	 addiu $a2, $zero, 0x64
	b .L00303108
	 daddu $s0, $zero, $zero
.L003030b8:
	lh $v0, 0xc($s1)
	subu $v0, $v0, $s2
	sh $v0, 0x0($s1)
	lh $v0, 0xe($s1)
	sh $v0, 0x2($s1)
	lh $v0, 0x10($s1)
	sh $v0, 0x4($s1)
	lw $v0, 0x14($s1)
	sw $v0, 0x8($s1)
	lw $a0, 0x8($s1)
	slti $v0, $a0, 0xa
	bne $v0, $zero, .L00303100
	 nop
	lh $a2, 0x0($s1)
	addiu $a1, $zero, 0x100
	addiu $a3, $zero, 0x1
	jal message_draw_aligned_string
	 daddu $t0, $zero, $zero
.L00303100:
	addiu $s0, $s0, 0x1
	addiu $s1, $s1, 0xc
.L00303108:
	lui $at, %hi(movie_scroll_text_shown_line_count)
	lh $v0, %lo(movie_scroll_text_shown_line_count)($at)
	slt $v0, $s0, $v0
	bne $v0, $zero, .L003030b8
	 lui $at, %hi(movie_scroll_text_finished_line_count)
	addu $v0, $s6, $s2
	lh $v1, %lo(movie_scroll_text_finished_line_count)($at)
	dsll32 $s6, $v0, 0x10
	dsra32 $s6, $s6, 0x10
	mtc1 $s6, $f0
	nop
	cvt.s.w $f0, $f0
	lui $at, %hi(movie_scroll_text_message_file)
	lw $v0, %lo(movie_scroll_text_message_file)($at)
	lui $at, %hi(movie_scroll_text_offset)
	swc1 $f0, %lo(movie_scroll_text_offset)($at)
	lhu $v0, 0x0($v0)
	slt $v0, $v1, $v0
	bne $v0, $zero, .L00303170
	 nop
	jal message_reset_style
	 nop
	lui $at, %hi(D_01d3055c)
	addiu $v0, $zero, 0x1
	b .L003038d8
	 sw $zero, %lo(D_01d3055c)($at)
.L00303170:
	daddu $s0, $zero, $zero
.L00303174:
	jal gs_display_get_picture_base
	 nop
	daddu $s1, $v0, $zero
	lui $a2, %hi(movie_scroll_text_message_file)
	lui $v0, %hi(D_01f6a4a4)
	daddu $v1, $zero, $zero
	addiu $v0, $v0, %lo(D_01f6a4a4)
	daddu $t1, $zero, $zero
	daddu $t2, $zero, $zero
	b .L0030322c
	 addiu $a2, $a2, %lo(movie_scroll_text_message_file)
.L003031a0:
	lw $t3, 0x8($v0)
	slti $at, $t3, 0xa
	beq $at, $zero, .L00303220
	 sll $a0, $t3, 0x4
	daddu $t5, $zero, $zero
	daddu $t0, $zero, $zero
	b .L003031e0
	 addu $a1, $a2, $a0
.L003031c0:
	addu $a0, $t0, $sp
	lw $a3, 0x80($a0)
	lw $a0, 0xd4($a1)
	beq $a3, $a0, .L003031f4
	 addiu $a0, $t5, 0x1
	addiu $t0, $t0, 0x4
	dsll32 $t5, $a0, 0x10
	dsra32 $t5, $t5, 0x10
.L003031e0:
	dsll32 $t4, $t5, 0x10
	dsra32 $t4, $t4, 0x10
	slt $a0, $t4, $s0
	bne $a0, $zero, .L003031c0
	 nop
.L003031f4:
	nop
	bne $t4, $s0, .L00303218
	 sll $a1, $t3, 0x4
	addu $a0, $t1, $sp
	addu $a1, $a2, $a1
	addiu $t1, $t1, 0x4
	lw $a1, 0xd4($a1)
	addiu $s0, $s0, 0x1
	sw $a1, 0x80($a0)
.L00303218:
	addu $a0, $t2, $sp
	sw $t4, 0xb0($a0)
.L00303220:
	addiu $t2, $t2, 0x4
	addiu $v1, $v1, 0x1
	addiu $v0, $v0, 0xc
.L0030322c:
	nop
	lui $at, %hi(movie_scroll_text_shown_line_count)
	lh $a0, %lo(movie_scroll_text_shown_line_count)($at)
	slt $a0, $v1, $a0
	bne $a0, $zero, .L003031a0
	 slt $at, $zero, $s0
	beq $at, $zero, .L00303854
	 daddu $s5, $zero, $zero
	daddu $s4, $zero, $zero
.L00303250:
	addu $v1, $s4, $sp
	addiu $v0, $s5, 0x10
	lw $s2, 0x80($v1)
	andi $a0, $v0, 0xffff
	lw $v0, 0x14($s2)
	jal draw_packet_begin_state
	 addu $s3, $s2, $v0
	lhu $a3, 0x8($s2)
	dsll32 $a1, $s1, 0x10
	lbu $v1, 0xd($s2)
	dsra32 $a1, $a1, 0x10
	lbu $t3, 0x1a($s2)
	sra $v0, $a3, 0x6
	bgez $a3, .L00303294
	 addu $a0, $s2, $v1
	addiu $v0, $a3, 0x3f
	sra $v0, $v0, 0x6
.L00303294:
	dsll32 $a2, $v0, 0x10
	daddu $t0, $zero, $zero
	srav $v0, $a3, $t3
	dsra32 $a2, $a2, 0x10
	dsll32 $t2, $v0, 0x10
	lbu $a3, 0x18($s2)
	lhu $v0, 0xa($s2)
	dsra32 $t2, $t2, 0x10
	daddu $t1, $zero, $zero
	srav $v0, $v0, $t3
	dsll32 $t3, $v0, 0x10
	jal draw_packet_add_texture_upload
	 dsra32 $t3, $t3, 0x10
	lbu $v0, 0x19($s2)
	slti $v0, $v0, 0x13
	bne $v0, $zero, .L00303340
	 nop
	lw $v0, 0x4($s3)
	bne $v0, $zero, .L00303314
	 nop
	lw $v0, 0x8($s3)
	addiu $a1, $zero, 0x3600
	lbu $t2, 0xe($s3)
	addiu $a2, $zero, 0x4
	lbu $t3, 0xf($s3)
	daddu $a3, $zero, $zero
	daddu $t0, $zero, $zero
	daddu $t1, $zero, $zero
	jal draw_packet_add_texture_upload
	 addu $a0, $s3, $v0
	b .L00303340
	 nop
.L00303314:
	nop
	lw $v0, 0x8($s3)
	addiu $a1, $zero, 0x3600
	addiu $a2, $zero, 0x4
	addiu $a3, $zero, 0x2
	daddu $t0, $zero, $zero
	daddu $t1, $zero, $zero
	addiu $t2, $zero, 0x100
	addiu $t3, $zero, 0x1
	jal draw_packet_add_texture_upload
	 addu $a0, $s3, $v0
.L00303340:
	jal draw_packet_end_state
	 nop
	addiu $v1, $s5, 0x10
	lui $v0, 0x1000
	andi $a3, $v1, 0xffff
	addiu $a1, $zero, 0xe
	dsll32 $v1, $v0, 0x0
	addiu $a2, $zero, -0x1
	ori $v0, $zero, 0x8000
	jal gs_packet_open
	 or $a0, $v0, $v1
	lui $at, %hi(draw_packet_write_cursor)
	addiu $a0, $zero, 0x3f
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $zero, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $a0, 0x0($v1)
	lbu $a0, 0x19($s2)
	slti $v0, $a0, 0x13
	bne $v0, $zero, .L003034f0
	 nop
	lw $v0, 0x4($s3)
	bne $v0, $zero, .L00303454
	 nop
	lhu $v1, 0x8($s2)
	bgez $v1, .L003033d0
	 sra $v0, $v1, 0x6
	addiu $v0, $v1, 0x3f
	sra $v0, $v0, 0x6
.L003033d0:
	dsll32 $v1, $v0, 0x0
	lbu $a2, 0x1c($s2)
	andi $v0, $a0, 0xff
	dsra32 $v1, $v1, 0x0
	dsll $a0, $v1, 0xe
	lbu $a1, 0x1d($s2)
	dsll32 $v1, $s1, 0x0
	dsll $v0, $v0, 0x14
	dsra32 $v1, $v1, 0x0
	lui $at, %hi(draw_packet_write_cursor)
	or $v1, $v1, $a0
	or $a3, $v0, $v1
	dsll $a2, $a2, 0x1a
	lw $v1, %lo(draw_packet_write_cursor)($at)
	lui $v0, 0x2006
	ori $v0, $v0, 0xc004
	or $a2, $a2, $a3
	dsll $a1, $a1, 0x1e
	dsll32 $v0, $v0, 0x0
	or $a1, $a1, $a2
	addiu $a0, $zero, 0x6
	or $a1, $a1, $v0
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $a1, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	b .L00303580
	 sd $a0, 0x0($v1)
.L00303454:
	nop
	lhu $v1, 0x8($s2)
	bgez $v1, .L0030346c
	 sra $v0, $v1, 0x6
	addiu $v0, $v1, 0x3f
	sra $v0, $v0, 0x6
.L0030346c:
	dsll32 $v1, $v0, 0x0
	lbu $a2, 0x1c($s2)
	andi $v0, $a0, 0xff
	dsra32 $v1, $v1, 0x0
	dsll $a0, $v1, 0xe
	lbu $a1, 0x1d($s2)
	dsll32 $v1, $s1, 0x0
	dsll $v0, $v0, 0x14
	dsra32 $v1, $v1, 0x0
	lui $at, %hi(draw_packet_write_cursor)
	or $v1, $v1, $a0
	or $a3, $v0, $v1
	dsll $a2, $a2, 0x1a
	lw $v1, %lo(draw_packet_write_cursor)($at)
	lui $v0, 0x2096
	ori $v0, $v0, 0xc004
	or $a2, $a2, $a3
	dsll $a1, $a1, 0x1e
	dsll32 $v0, $v0, 0x0
	or $a1, $a1, $a2
	addiu $a0, $zero, 0x6
	or $a1, $a1, $v0
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $a1, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	b .L00303580
	 sd $a0, 0x0($v1)
.L003034f0:
	lhu $v1, 0x8($s2)
	bgez $v1, .L00303504
	 sra $v0, $v1, 0x6
	addiu $v0, $v1, 0x3f
	sra $v0, $v0, 0x6
.L00303504:
	dsll32 $v1, $v0, 0x0
	lbu $a2, 0x1c($s2)
	andi $v0, $a0, 0xff
	dsra32 $v1, $v1, 0x0
	dsll $a0, $v1, 0xe
	lbu $a1, 0x1d($s2)
	dsll32 $v1, $s1, 0x0
	dsll $v0, $v0, 0x14
	dsra32 $v1, $v1, 0x0
	lui $at, %hi(draw_packet_write_cursor)
	or $v1, $v1, $a0
	or $a3, $v0, $v1
	dsll $a2, $a2, 0x1a
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $zero, 0x4
	or $a2, $a2, $a3
	dsll $a1, $a1, 0x1e
	dsll32 $v0, $v0, 0x0
	or $a1, $a1, $a2
	or $a1, $a1, $v0
	addiu $a0, $zero, 0x6
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $a1, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $a0, 0x0($v1)
.L00303580:
	lui $at, %hi(draw_packet_write_cursor)
	lw $t6, %lo(draw_packet_write_cursor)($at)
	ori $v0, $zero, 0x8080
	dsll $v1, $v0, 0x10
	addiu $t5, $zero, 0x14
	lui $v0, 0x4400
	ori $a3, $v1, 0x8080
	dsll32 $v1, $v0, 0x0
	lui $t4, 0x3
	ori $v0, $zero, 0x8000
	addiu $t3, $zero, 0x47
	or $a0, $v0, $v1
	addiu $t2, $zero, 0x5
	addiu $a1, $t6, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $a1, %lo(draw_packet_write_cursor)($at)
	addiu $t1, $zero, 0x8
	sd $zero, 0x0($t6)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $t0, $zero, 0x116
	addiu $a2, $zero, 0x1
	addiu $a1, $zero, 0x53d3
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $t5, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $t4, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $t3, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $t2, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $t1, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $t0, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $zero, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $a3, 0x0($v1)
	lui $at, %hi(draw_packet_write_cursor)
	lw $v1, %lo(draw_packet_write_cursor)($at)
	addiu $v0, $v1, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $v0, %lo(draw_packet_write_cursor)($at)
	jal gs_packet_next_tag
	 sd $a2, 0x0($v1)
	lui $t0, %hi(D_01f6a4a4)
	lui $v1, %hi(movie_scroll_text_message_file)
	dsll32 $a3, $s6, 0x10
	addiu $t0, $t0, %lo(D_01f6a4a4)
	daddu $t1, $zero, $zero
	daddu $a2, $zero, $zero
	addiu $v1, $v1, %lo(movie_scroll_text_message_file)
	dsra32 $a3, $a3, 0x10
	daddu $a0, $zero, $zero
	b .L0030381c
	 daddu $a1, $zero, $zero
.L003036dc:
	nop
	lw $t2, 0x8($t0)
	slti $at, $t2, 0xa
	beq $at, $zero, .L00303804
	 addu $v0, $a2, $sp
	lw $v0, 0xb0($v0)
	bne $s5, $v0, .L00303804
	 nop
	sll $v0, $t2, 0x4
	lui $at, %hi(draw_packet_write_cursor)
	lw $t3, %lo(draw_packet_write_cursor)($at)
	addu $v0, $v1, $v0
	lh $t5, 0xde($v0)
	lh $t4, 0xe0($v0)
	addiu $t2, $t3, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	dsll $t5, $t5, 0x4
	sw $t2, %lo(draw_packet_write_cursor)($at)
	dsll $t2, $t4, 0x14
	lui $at, %hi(draw_packet_write_cursor)
	or $t2, $t5, $t2
	sd $t2, 0x0($t3)
	lh $t4, 0x0($t0)
	lh $t2, 0xd8($v0)
	lw $t3, %lo(draw_packet_write_cursor)($at)
	addiu $t4, $t4, 0x700
	subu $t4, $t4, $a3
	addiu $t2, $t2, 0x700
	sll $t4, $t4, 0x4
	sll $t2, $t2, 0x4
	pextlh $t4, $t4, $t2
	pextlw $t4, $a0, $t4
	addiu $t2, $t3, 0x8
	lui $at, %hi(draw_packet_write_cursor)
	sw $t2, %lo(draw_packet_write_cursor)($at)
	sd $t4, 0x0($t3)
	lui $at, %hi(draw_packet_write_cursor)
	lw $t3, %lo(draw_packet_write_cursor)($at)
	lh $t4, 0xe0($v0)
	lh $t2, 0xdc($v0)
	lh $t6, 0xde($v0)
	lh $t5, 0xda($v0)
	lui $at, %hi(draw_packet_write_cursor)
	addu $t2, $t4, $t2
	dsll32 $t4, $t2, 0x0
	addu $t5, $t6, $t5
	addiu $t2, $t3, 0x8
	dsll32 $t5, $t5, 0x0
	sw $t2, %lo(draw_packet_write_cursor)($at)
	dsra32 $t5, $t5, 0x0
	dsra32 $t4, $t4, 0x0
	dsll $t5, $t5, 0x4
	dsll $t2, $t4, 0x14
	or $t2, $t5, $t2
	lui $at, %hi(draw_packet_write_cursor)
	sd $t2, 0x0($t3)
	lh $t3, 0xd8($v0)
	lh $t5, 0xdc($v0)
	lh $t4, 0x0($t0)
	lw $t2, %lo(draw_packet_write_cursor)($at)
	addiu $t3, $t3, 0x700
	lh $v0, 0xda($v0)
	addiu $t4, $t4, 0x700
	subu $t4, $t4, $a3
	lui $at, %hi(draw_packet_write_cursor)
	addu $t4, $t5, $t4
	addu $v0, $t3, $v0
	sll $t3, $t4, 0x4
	sll $v0, $v0, 0x4
	pextlh $t3, $t3, $v0
	addiu $v0, $t2, 0x8
	pextlw $t3, $a1, $t3
	sw $v0, %lo(draw_packet_write_cursor)($at)
	sd $t3, 0x0($t2)
.L00303804:
	nop
	addiu $v0, $t1, 0x1
	dsll32 $t1, $v0, 0x10
	addiu $a2, $a2, 0x4
	addiu $t0, $t0, 0xc
	dsra32 $t1, $t1, 0x10
.L0030381c:
	nop
	lui $at, %hi(movie_scroll_text_shown_line_count)
	lh $v0, %lo(movie_scroll_text_shown_line_count)($at)
	dsll32 $t2, $t1, 0x10
	dsra32 $t2, $t2, 0x10
	slt $v0, $t2, $v0
	bne $v0, $zero, .L003036dc
	 nop
	jal gs_packet_close
	 nop
	addiu $s5, $s5, 0x1
	slt $v0, $s5, $s0
	bne $v0, $zero, .L00303250
	 addiu $s4, $s4, 0x4
.L00303854:
	nop
	jal global_flag_is_set
	 addiu $a0, $zero, 0x10
	beq $v0, $zero, .L003038ac
	 lui $at, 0x1f7
	lui $at, %hi(movie_scroll_text_offset)
	lui $v0, 0x4180
	lwc1 $f1, %lo(movie_scroll_text_offset)($at)
	lui $v1, 0x4100
	mtc1 $v0, $f2
	mtc1 $v1, $f3
	lui $v0, 0x40e0
	mtc1 $v0, $f0
	nop
	mul.s $f1, $f2, $f1
	lui $at, %hi(D_01d3055c)
	mul.s $f1, $f3, $f1
	div.s $f0, $f1, $f0
	cvt.w.s $f0, $f0
	mfc1 $v0, $f0
	b .L003038d4
	 sw $v0, %lo(D_01d3055c)($at)
.L003038ac:
	lui $v0, 0x4180
	lwc1 $f0, %lo(D_01d2a49c)($at)
	mtc1 $v0, $f1
	nop
	mul.s $f0, $f1, $f0
	lui $at, %hi(D_01d3055c)
	cvt.w.s $f0, $f0
	mfc1 $v0, $f0
	nop
	sw $v0, %lo(D_01d3055c)($at)
.L003038d4:
	daddu $v0, $zero, $zero
.L003038d8:
	ld $ra, 0x70($sp)
	lq $s6, 0x60($sp)
	lq $s5, 0x50($sp)
	lq $s4, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0xe0
