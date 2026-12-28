/* FUN_00349ee8, 164 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_get_osd_config_param2
kernel_get_osd_config_param2:
	addu $a3, $a1, $a2
	sltiu $v0, $a3, 0x81
	bne $v0, $zero, .L00349f14
	 daddu $t2, $a0, $zero
	sltiu $v0, $a2, 0x80
	beq $v0, $zero, .L00349f0c
	 addiu $v0, $zero, 0x80
	b .L00349f14
	 subu $a1, $v0, $a2
.L00349f0c:
	addiu $a2, $zero, 0x80
	daddu $a1, $zero, $zero
.L00349f14:
	addu $a1, $a1, $a2
	sltu $v0, $a2, $a1
	beq $v0, $zero, .L00349f5c
	 daddu $t0, $zero, $zero
	daddu $a3, $a1, $zero
	lui $t1, 0x8007
	lui $a1, 0x8007
.L00349f30:
	addiu $v0, $a1, 0x47b0
	addu $a0, $t2, $t0
	addu $v0, $a2, $v0
	addiu $t0, $t0, 0x1
	lbu $v1, 0x0($v0)
	addiu $a2, $a2, 0x1
	sltu $v0, $a2, $a3
	bne $v0, $zero, .L00349f30
	 sb $v1, 0x0($a0)
	b .L00349f64
	 ld $v1, 0x4700($t1)
.L00349f5c:
	lui $t1, 0x8007
	ld $v1, 0x4700($t1)
.L00349f64:
	dsll $v0, $v1, 0x1a
	dsra32 $v0, $v0, 0x0
	andi $v0, $v0, 0x7
	bne $v0, $zero, .L00349f80
	 nop
	jr $ra
	 daddu $v0, $zero, $zero
.L00349f80:
	dsrl32 $v0, $v1, 0xc
	jr $ra
	 andi $v0, $v0, 0xf
