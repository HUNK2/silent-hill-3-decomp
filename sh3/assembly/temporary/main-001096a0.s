/* FUN_001096a0, 72 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl FUN_001096a0
FUN_001096a0:
	mfc0 $v1, $12
	lui $v0, 0x1
	and $v1, $v1, $v0
	beq $v1, $zero, .L001096dc
	 sltu $a0, $zero, $v1
	nop
.L001096b8:
	di
	sync.p
	mfc0 $v0, $12
	lui $v1, 0x1
	and $v0, $v0, $v1
	bne $v0, $zero, .L001096b8
	 nop
	jr $ra
	 daddu $v0, $a0, $zero
.L001096dc:
	daddu $a0, $zero, $zero
	jr $ra
	 daddu $v0, $a0, $zero
