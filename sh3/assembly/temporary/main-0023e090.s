/* FUN_0023e090, 408 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_0023e090
FUN_0023e090:
	addiu $sp, $sp, -0xe0
	lui $v0, %hi(D_003929f0)
	sd $ra, 0x20($sp)
	addiu $v0, $v0, %lo(D_003929f0)
	sq $s1, 0x10($sp)
	addiu $v1, $sp, 0x30
	sq $s0, 0x0($sp)
	addiu $a0, $zero, 0x2
	lq $v0, 0x0($v0)
	jal FUN_0013a810
	 sq $v0, 0x0($v1)
	jal FUN_00256e30
	 daddu $s1, $v0, $zero
	beq $v0, $zero, .L0023e214
	 nop
	lw $s0, 0x0($s1)
	jal FUN_00256cc0
	 daddu $a0, $zero, $zero
	jal FUN_00256dd0
	 addiu $a0, $sp, 0xc0
	jal FUN_00256d90
	 addiu $a0, $sp, 0xd0
	sw $zero, 0xc($s0)
	addiu $v0, $zero, 0xe
	sw $v0, 0x8($s0)
	addiu $v1, $zero, 0x47
	lui $v0, 0x1000
	sw $v0, 0x4($s0)
	ori $v0, $zero, 0x8005
	sw $v0, 0x0($s0)
	addiu $s0, $s0, 0x10
	lui $v0, 0x5
	sd $v1, 0x8($s0)
	ori $v0, $v0, 0x2
	sd $v0, 0x0($s0)
	addiu $v0, $zero, 0x4e
	addiu $s0, $s0, 0x10
	jal FUN_001d0670
	 sd $v0, 0x8($s0)
	dsll32 $a0, $v0, 0x0
	addiu $v0, $zero, 0x1
	dsra32 $a0, $a0, 0x0
	dsll32 $v1, $v0, 0x0
	lui $v0, 0x3a00
	or $v0, $v0, $v1
	or $v0, $a0, $v0
	sd $v0, 0x0($s0)
	addiu $s0, $s0, 0x10
	jal FUN_00256d40
	 daddu $a0, $s0, $zero
	addiu $s0, $s0, 0x10
	jal FUN_00256d20
	 daddu $a0, $s0, $zero
	addiu $s0, $s0, 0x10
	addiu $v0, $zero, 0x8
	sd $v0, 0x8($s0)
	addiu $a0, $sp, 0x80
	sd $zero, 0x0($s0)
	jal FUN_001b4330
	 addiu $s0, $s0, 0x10
	jal FUN_001b4300
	 addiu $a0, $sp, 0x40
	addiu $a0, $sp, 0x40
	jal FUN_0023d760
	 addiu $a1, $sp, 0x80
	ctc2 $zero, $vi18
	lui $v0, 0x302e
	ori $v0, $v0, 0x4000
	ori $v1, $zero, 0x8006
	dsll32 $a0, $v0, 0x0
	daddu $a2, $zero, $zero
	or $v1, $v1, $a0
	addiu $v0, $zero, 0x412
	sd $v1, 0x0($s0)
	sd $v0, 0x8($s0)
	b .L0023e200
	 addiu $s0, $s0, 0x10
.L0023e1c4:
	lui $v0, %hi(D_003928d0)
	addu $v1, $v1, $a2
	addiu $v0, $v0, %lo(D_003928d0)
	sll $v1, $v1, 0x4
	daddu $a0, $s0, $zero
	jal FUN_0023d790
	 addu $a1, $v0, $v1
	beq $v0, $zero, .L0023e1f4
	 nop
	lw $v0, 0x2c($s0)
	ori $v0, $v0, 0x8000
	sw $v0, 0x2c($s0)
.L0023e1f4:
	nop
	addiu $s0, $s0, 0x30
	addiu $a2, $a2, 0x1
.L0023e200:
	slti $v0, $a2, 0x6
	bne $v0, $zero, .L0023e1c4
	 sll $v1, $a2, 0x1
	jal FUN_00256d00
	 sw $s0, 0x0($s1)
.L0023e214:
	ld $ra, 0x20($sp)
	lq $s1, 0x10($sp)
	lq $s0, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0xe0
