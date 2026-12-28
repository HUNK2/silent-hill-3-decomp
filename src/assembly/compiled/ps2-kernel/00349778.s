/* FUN_00349778, 304 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_expand_scratch_pad
kernel_expand_scratch_pad:
	addiu $sp, $sp, -0x30
	sd $s0, 0x10($sp)
	daddu $s0, $a0, $zero
	andi $v0, $s0, 0xfff
	bne $v0, $zero, .L003497a8
	 sd $ra, 0x20($sp)
	lui $v0, 0xf
	addiu $v1, $s0, -0x1
	ori $v0, $v0, 0xfffe
	sltu $v0, $v0, $v1
	bne $v0, $zero, .L003497b0
	 lui $a0, 0x7000
.L003497a8:
	b .L00349898
	 addiu $v0, $zero, -0x1
.L003497b0:
	daddu $a1, $sp, $zero
	ori $a0, $a0, 0x4000
	ori $a2, $sp, 0x4
	jal FUN_00075158
	 ori $a3, $sp, 0x8
	daddu $a1, $v0, $zero
	bgez $a1, .L003497f0
	 nop
	beq $s0, $zero, .L00349898
	 daddu $v0, $zero, $zero
	mfc0 $a1, $6
	addiu $v0, $a1, 0x1
	mtc0 $v0, $6
	sync.p
	b .L00349838
	 nop
.L003497f0:
	bne $s0, $zero, .L00349838
	 addiu $v0, $a1, -0x1
	lui $v1, 0xe001
	sll $v0, $v0, 0xd
	addu $a2, $v0, $v1
	mfc0 $v0, $6
	addiu $v0, $v0, -0x1
	mtc0 $v0, $6
	mtc0 $a1, $0
	mtc0 $zero, $5
	mtc0 $a2, $10
	mtc0 $zero, $2
	mtc0 $zero, $3
	sync.p
	tlbwi
	sync.p
	b .L00349898
	 daddu $v0, $zero, $zero
.L00349838:
	lui $v0, 0xffff
	addiu $a0, $s0, 0x1000
	ori $v0, $v0, 0xf000
	lui $a2, 0x7000
	and $a0, $a0, $v0
	sw $zero, 0x0($sp)
	and $v0, $s0, $v0
	srl $a0, $a0, 0x6
	srl $v0, $v0, 0x6
	ori $a0, $a0, 0x1f
	ori $v0, $v0, 0x1f
	ori $a2, $a2, 0x4000
	sw $v0, 0x4($sp)
	sw $a0, 0x8($sp)
	mtc0 $a1, $0
	daddu $v1, $zero, $zero
	mtc0 $v1, $5
	mtc0 $a2, $10
	mtc0 $v0, $2
	mtc0 $a0, $3
	sync.p
	tlbwi
	sync.p
	daddu $v0, $a1, $zero
.L00349898:
	ld $ra, 0x20($sp)
	ld $s0, 0x10($sp)
	jr $ra
	 addiu $sp, $sp, 0x30
