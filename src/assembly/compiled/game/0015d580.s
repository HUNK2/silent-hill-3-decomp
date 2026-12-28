/* FUN_0015d580, 1164 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl message_build_sprite_packet
message_build_sprite_packet:
	addiu $sp, $sp, -0xd0
	lui $a0, 0x2
	sd $ra, 0x90($sp)
	lui $v1, %hi(message_work)
	sq $s8, 0x80($sp)
	ori $v0, $a0, 0xac
	sq $s7, 0x70($sp)
	addiu $v1, $v1, %lo(message_work)
	sq $s6, 0x60($sp)
	addu $v0, $v1, $v0
	sq $s5, 0x50($sp)
	sq $s4, 0x40($sp)
	sq $s3, 0x30($sp)
	sq $s2, 0x20($sp)
	sq $s1, 0x10($sp)
	sq $s0, 0x0($sp)
	lw $v0, 0x0($v0)
	andi $v0, $v0, 0x1000
	bne $v0, $zero, .L0015d5e4
	 lui $at, %hi(draw_packet_free_position)
	ori $v0, $a0, 0x1576
	addu $v0, $v1, $v0
	lh $v0, 0x0($v0)
	bne $v0, $zero, .L0015d618
	 nop
.L0015d5e4:
	addiu $v1, $zero, -0x40
	lw $a0, %lo(draw_packet_free_position)($at)
	lui $v0, 0x7000
	addiu $a0, $a0, 0x3f
	lui $at, %hi(draw_packet_free_position)
	and $v1, $a0, $v1
	sd $v0, 0x0($v1)
	dsll32 $v0, $v1, 0x4
	sd $zero, 0x8($v1)
	addiu $v1, $v1, 0x10
	dsrl32 $v0, $v0, 0x4
	b .L0015d9dc
	 sw $v1, %lo(draw_packet_free_position)($at)
.L0015d618:
	lui $at, %hi(draw_packet_free_position)
	addiu $v1, $zero, -0x40
	lw $v0, %lo(draw_packet_free_position)($at)
	daddu $a0, $zero, $zero
	daddu $s2, $zero, $zero
	lui $s5, 0x7000
	lui $at, %hi(D_01d2ff18)
	addiu $a1, $v0, 0x3f
	lw $s3, %lo(D_01d2ff18)($at)
	and $s6, $a1, $v1
	daddu $s1, $s6, $zero
	lui $at, %hi(D_01d30530)
	lw $s4, %lo(D_01d30530)($at)
	lui $at, %hi(D_01d30528)
	lhu $s8, %lo(D_01d30528)($at)
	lui $at, %hi(D_01d3052c)
	lhu $s7, %lo(D_01d3052c)($at)
	lui $at, %hi(D_01d30540)
	lh $v0, %lo(D_01d30540)($at)
	lui $at, %hi(D_01d30544)
	sll $v0, $v0, 0x3
	lh $v1, %lo(D_01d30544)($at)
	sh $v0, 0xa0($sp)
	sll $v0, $v1, 0x3
	jal scratchpad_dma_wait_to
	 sh $v0, 0xb0($sp)
	jal scratchpad_dma_wait_from
	 daddu $a0, $zero, $zero
	dsll32 $v0, $s6, 0x4
	lui $at, %hi(draw_packet_memory)
	dsrl32 $v0, $v0, 0x4
	sw $v0, 0xc0($sp)
	lui $v0, 0x8
	lw $a0, 0xc0($sp)
	ori $v1, $v0, 0x2000
	lw $v0, %lo(draw_packet_memory)($at)
	jal SyncDCache
	 addu $a1, $v0, $v1
	lui $at, %hi(draw_packet_memory)
	lw $a0, 0xc0($sp)
	lw $v0, %lo(draw_packet_memory)($at)
	lui $at, 0x8
	ori $at, $at, 0x2000
	jal InvalidDCache
	 addu $a1, $v0, $at
	lui $at, 0x7000
	lui $v0, 0x10ab
	sd $zero, 0x0($at)
	ori $v0, $v0, 0x4000
	lui $at, 0x7000
	dsll32 $v1, $v0, 0x0
	sd $zero, 0x8($at)
	addiu $v0, $zero, 0x9
	or $v0, $v0, $v1
	lui $at, 0x7000
	sd $v0, 0x10($at)
	addiu $v1, $zero, 0xe
	lui $at, 0x7000
	addiu $v0, $zero, 0x3f
	sd $v1, 0x18($at)
	addiu $a1, $zero, 0x1
	lui $at, 0x7000
	addiu $t5, $zero, 0x6
	sd $zero, 0x20($at)
	addiu $t4, $zero, 0x5
	lui $at, 0x7000
	addiu $t3, $zero, 0x8
	sd $v0, 0x28($at)
	addiu $t2, $zero, 0x44
	lui $at, %hi(message_font_texture_register)
	lui $v0, 0x3a00
	ld $t6, %lo(message_font_texture_register)($at)
	addiu $t1, $zero, 0x42
	lui $t0, 0x3
	addiu $a3, $zero, 0x47
	addiu $a2, $zero, 0x14
	ori $v0, $v0, 0x1c0
	dsll32 $v1, $a1, 0x0
	or $a0, $v0, $v1
	addiu $v1, $zero, 0x4e
	addiu $v0, $zero, 0x46
	lui $at, 0x7000
	sd $t6, 0x30($at)
	lui $at, 0x7000
	sd $t5, 0x38($at)
	lui $at, 0x7000
	sd $t4, 0x40($at)
	lui $at, 0x7000
	sd $t3, 0x48($at)
	lui $at, 0x7000
	sd $t2, 0x50($at)
	lui $at, 0x7000
	sd $t1, 0x58($at)
	lui $at, 0x7000
	sd $t0, 0x60($at)
	lui $at, 0x7000
	sd $a3, 0x68($at)
	lui $at, 0x7000
	sd $zero, 0x70($at)
	lui $at, 0x7000
	sd $a2, 0x78($at)
	lui $at, 0x7000
	sd $a0, 0x80($at)
	lui $at, 0x7000
	sd $v1, 0x88($at)
	lui $at, 0x7000
	sd $a1, 0x90($at)
	lui $at, 0x7000
	sd $v0, 0x98($at)
	lui $at, %hi(message_state_flags)
	lw $v0, %lo(message_state_flags)($at)
	andi $v0, $v0, 0x2000
	beq $v0, $zero, .L0015d7f8
	 lui $at, 0x1d3
	lui $at, %hi(D_01d30534)
	addiu $s5, $s5, 0xa8
	lwu $v0, %lo(D_01d30534)($at)
	lui $at, 0x7000
	b .L0015d818
	 sd $v0, 0xa0($at)
.L0015d7f8:
	lui $v0, 0xff00
	lw $v1, 0x534($at)
	addiu $s5, $s5, 0xa8
	or $v0, $v1, $v0
	lui $at, 0x7000
	dsll32 $v0, $v0, 0x0
	dsrl32 $v0, $v0, 0x0
	sd $v0, 0xa0($at)
.L0015d818:
	addiu $v1, $zero, 0x1
	lui $v0, 0x4400
	sd $v1, 0x0($s5)
	dsll32 $a0, $v0, 0x0
	ori $v1, $zero, 0x8000
	addiu $v0, $zero, 0x53d3
	or $v1, $v1, $a0
	lui $at, %hi(message_sprite_count)
	sd $v1, 0x8($s5)
	sd $v0, 0x10($s5)
	lh $s0, %lo(message_sprite_count)($at)
	blez $s0, .L0015d928
	 addiu $s5, $s5, 0x18
.L0015d84c:
	lui $v0, 0x7000
	ori $v0, $v0, 0x2000
	addu $v0, $s2, $v0
	bne $s5, $v0, .L0015d880
	 addiu $a0, $zero, 0x200
	daddu $a1, $s2, $zero
	jal scratchpad_dma_start_from
	 daddu $a2, $s1, $zero
	xori $s2, $s2, 0x2000
	lui $v0, 0x7000
	andi $v1, $s2, 0x3fff
	addiu $s1, $s1, 0x2000
	addu $s5, $v1, $v0
.L0015d880:
	lhu $v0, 0xa0($sp)
	dsll32 $t2, $s8, 0x10
	dsll32 $a1, $s7, 0x10
	lh $t1, 0x0($s3)
	dsra32 $t2, $t2, 0x10
	lh $t0, 0x2($s3)
	dsra32 $a1, $a1, 0x10
	lhu $a3, 0x4($s3)
	addiu $s0, $s0, -0x1
	lhu $a2, 0x6($s3)
	daddu $a0, $v0, $zero
	lhu $v0, 0xb0($sp)
	addu $t1, $t2, $t1
	addiu $s3, $s3, 0x8
	daddu $v1, $v0, $zero
	addu $v0, $a1, $t0
	andi $t0, $t1, 0xffff
	andi $a1, $v0, 0xffff
	pextlh $v0, $a1, $t0
	addu $v1, $a1, $v1
	addu $a0, $t0, $a0
	pextlh $t0, $v1, $a0
	addiu $v1, $a3, 0x8
	dsll $a1, $a3, 0x4
	dsll $a0, $a2, 0x14
	dsll32 $v1, $v1, 0x0
	or $a0, $a1, $a0
	dsra32 $v1, $v1, 0x0
	sd $a0, 0x0($s5)
	pextlw $v0, $s4, $v0
	dsll $a0, $v1, 0x4
	sd $v0, 0x8($s5)
	addiu $v1, $a2, 0x8
	dsll32 $v1, $v1, 0x0
	dsra32 $v1, $v1, 0x0
	dsll $v1, $v1, 0x14
	or $v1, $a0, $v1
	pextlw $t0, $s4, $t0
	sd $v1, 0x10($s5)
	sd $t0, 0x18($s5)
	bgtz $s0, .L0015d84c
	 addiu $s5, $s5, 0x20
.L0015d928:
	lui $v0, 0x7000
	addu $v0, $s2, $v0
	subu $v0, $s5, $v0
	srl $s0, $v0, 0x4
	blez $s0, .L0015d95c
	 subu $v0, $s1, $s6
	daddu $a1, $s2, $zero
	daddu $a0, $s0, $zero
	jal scratchpad_dma_start_from
	 daddu $a2, $s1, $zero
	sll $v0, $s0, 0x4
	addu $s1, $s1, $v0
	subu $v0, $s1, $s6
.L0015d95c:
	daddu $a0, $zero, $zero
	jal scratchpad_dma_wait_from
	 srl $s0, $v0, 0x4
	slti $at, $s0, 0xd
	beq $at, $zero, .L0015d998
	 addiu $a1, $s0, -0x1
	lui $v1, 0x7000
	lui $at, %hi(draw_packet_free_position)
	sw $v1, 0x0($s6)
	daddu $v0, $s6, $zero
	lw $v1, %lo(draw_packet_free_position)($at)
	addiu $v1, $v1, 0x8
	lui $at, %hi(draw_packet_free_position)
	b .L0015d9dc
	 sw $v1, %lo(draw_packet_free_position)($at)
.L0015d998:
	lui $a0, 0x7000
	lui $v1, 0x5000
	or $a0, $a1, $a0
	addiu $v0, $s0, -0xc
	sw $a0, 0x0($s6)
	or $v1, $a1, $v1
	sra $a0, $v0, 0x1
	bgez $v0, .L0015d9c4
	 sw $v1, 0xc($s6)
	addiu $v0, $v0, 0x1
	sra $a0, $v0, 0x1
.L0015d9c4:
	lw $v1, 0xb0($s6)
	lui $at, %hi(draw_packet_free_position)
	lw $v0, 0xc0($sp)
	or $v1, $v1, $a0
	sw $v1, 0xb0($s6)
	sw $s1, %lo(draw_packet_free_position)($at)
.L0015d9dc:
	ld $ra, 0x90($sp)
	lq $s8, 0x80($sp)
	lq $s7, 0x70($sp)
	lq $s6, 0x60($sp)
	lq $s5, 0x50($sp)
	lq $s4, 0x40($sp)
	lq $s3, 0x30($sp)
	lq $s2, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0xd0
