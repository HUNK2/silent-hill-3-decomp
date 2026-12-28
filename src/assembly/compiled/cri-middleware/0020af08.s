/* FUN_0020af08, 672 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl PS2RNA_Init
PS2RNA_Init:
	addiu $sp, $sp, -0x60
	lui $v0, %hi(D_0037d958)
	sd $s7, 0x48($sp)
	lui $s7, %hi(D_0037e930)
	sd $s0, 0x10($sp)
	addiu $v0, $v0, %lo(D_0037d958)
	sd $s1, 0x18($sp)
	sd $s2, 0x20($sp)
	sd $s3, 0x28($sp)
	sd $s4, 0x30($sp)
	sd $s5, 0x38($sp)
	sd $s6, 0x40($sp)
	sd $ra, 0x50($sp)
	lw $v1, %lo(D_0037e930)($s7)
	lw $a0, 0x0($v0)
	bnel $v1, $zero, .L0020b17c
	 addiu $v1, $s7, %lo(D_0037e930)
	lui $s0, %hi(D_003812c8)
	lui $s3, %hi(D_0037e938)
	jal sjrmt_init
	 addiu $s0, $s0, %lo(D_003812c8)
	jal SJX_Init
	 addiu $s1, $s3, %lo(D_0037e938)
	jal DTX_Init
	 lui $s4, %hi(D_003812c4)
	jal ps2rna_init_psj
	 lui $s2, %hi(D_0037e934)
	daddu $a0, $s0, $zero
	addiu $s0, $s0, 0x40
	daddu $a1, $zero, $zero
	jal FUN_00110668
	 addiu $a2, $zero, 0x8d0
	addiu $v0, $zero, -0x40
	lw $v1, 0x0($s1)
	and $s0, $s0, $v0
	addiu $v0, $zero, 0x880
	sw $s0, %lo(D_0037e934)($s2)
	bne $v1, $zero, .L0020aff0
	 sw $v0, %lo(D_003812c4)($s4)
	jal sceSifAllocIopHeap
	 addiu $a0, $zero, 0x8d0
	bne $v0, $zero, .L0020aff0
	 sw $v0, 0x0($s1)
	lui $a0, %hi(D_003c3918)
	addiu $a1, $zero, 0x8d0
	jal debug_printf
	 addiu $a0, $a0, %lo(D_003c3918)
	lui $a0, %hi(D_003c3960)
	jal debug_printf
	 addiu $a0, $a0, %lo(D_003c3960)
.L0020afd0:
	nop
	nop
	nop
	nop
	nop
	b .L0020afd0
	 nop
	nop
.L0020aff0:
	addiu $s0, $s3, %lo(D_0037e938)
	lui $s6, %hi(D_003c37e0)
	lw $a2, 0x0($s0)
	addiu $a0, $s6, %lo(D_003c37e0)
	jal debug_printf
	 addiu $a1, $zero, 0x8d0
	lui $t0, %hi(D_0037e93c)
	lw $v0, 0x0($s0)
	lui $s0, %hi(D_003812c0)
	addiu $v1, $zero, -0x40
	lw $a1, %lo(D_0037e934)($s2)
	addiu $v0, $v0, 0x40
	lw $a3, %lo(D_003812c4)($s4)
	and $v0, $v0, $v1
	addiu $a0, $zero, 0x1
	daddu $a2, $v0, $zero
	jal DTX_Create
	 sw $v0, %lo(D_0037e93c)($t0)
	bne $v0, $zero, .L0020b070
	 sw $v0, %lo(D_003812c0)($s0)
	lui $a0, %hi(D_003c3990)
	jal debug_printf
	 addiu $a0, $a0, %lo(D_003c3990)
	nop
.L0020b050:
	nop
	nop
	nop
	nop
	nop
	b .L0020b050
	 nop
	nop
.L0020b070:
	addiu $s0, $s0, %lo(D_003812c0)
	lui $a1, %hi(D_0020ac28)
	lw $a0, 0x0($s0)
	addiu $a1, $a1, %lo(D_0020ac28)
	daddu $a2, $zero, $zero
	jal dtx_set_receive_callback
	 lui $s1, %hi(D_0037e91c)
	lui $a1, %hi(D_0020ac88)
	lw $a0, 0x0($s0)
	addiu $a1, $a1, %lo(D_0020ac88)
	daddu $a2, $zero, $zero
	jal dtx_set_send_callback
	 addiu $s4, $s1, %lo(D_0037e91c)
	lw $v0, 0x0($s4)
	bne $v0, $zero, .L0020b130
	 lui $s3, %hi(D_0037e924)
	lui $v0, %hi(D_0037e900)
	lui $s5, %hi(D_0037e918)
	lw $v1, %lo(D_0037e900)($v0)
	addiu $s0, $s5, %lo(D_0037e918)
	daddu $s2, $s5, $zero
	sll $v0, $v1, 0xa
	sw $v1, %lo(D_0037e924)($s3)
	addiu $v0, $v0, 0x40
	sw $v0, 0x0($s0)
	jal sceSifAllocIopHeap
	 daddu $a0, $v0, $zero
	bne $v0, $zero, .L0020b118
	 sw $v0, 0x0($s4)
	lui $a0, %hi(D_003c39b8)
	lw $a1, 0x0($s0)
	jal debug_printf
	 addiu $a0, $a0, %lo(D_003c39b8)
	nop
.L0020b0f8:
	nop
	nop
	nop
	nop
	nop
	b .L0020b0f8
	 nop
	nop
.L0020b118:
	lw $a1, -0x16e8($s2)
	addiu $a0, $s6, %lo(D_003c37e0)
	jal debug_printf
	 lw $a2, %lo(D_0037e91c)($s1)
	b .L0020b138
	 lw $v0, %lo(D_0037e91c)($s1)
.L0020b130:
	lui $s5, %hi(D_0037e918)
	lw $v0, %lo(D_0037e91c)($s1)
.L0020b138:
	addiu $v1, $zero, -0x40
	lw $a1, %lo(D_0037e924)($s3)
	lui $t1, %hi(D_0037e920)
	addiu $v0, $v0, 0x3f
	addiu $a0, $zero, 0xa
	and $v0, $v0, $v1
	lw $v1, %lo(D_0037e918)($s5)
	sw $a1, 0x0($sp)
	daddu $a1, $sp, $zero
	addiu $a2, $zero, 0x3
	daddu $a3, $zero, $zero
	daddu $t0, $zero, $zero
	sw $v0, 0x4($sp)
	sw $v0, %lo(D_0037e920)($t1)
	jal dtx_call_server
	 sw $v1, 0x8($sp)
	addiu $v1, $s7, %lo(D_0037e930)
.L0020b17c:
	ld $s7, 0x48($sp)
	lw $v0, 0x0($v1)
	ld $s0, 0x10($sp)
	ld $s1, 0x18($sp)
	addiu $v0, $v0, 0x1
	ld $s2, 0x20($sp)
	ld $s3, 0x28($sp)
	ld $s4, 0x30($sp)
	ld $s5, 0x38($sp)
	ld $s6, 0x40($sp)
	ld $ra, 0x50($sp)
	sw $v0, 0x0($v1)
	jr $ra
	 addiu $sp, $sp, 0x60
