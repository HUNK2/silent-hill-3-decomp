/* FUN_003496d8, 76 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_get_tlb_entry
kernel_get_tlb_entry:
	sltiu $v0, $a0, 0x30
	bne $v0, $zero, .L003496ec
	 nop
	jr $ra
	 addiu $v0, $zero, -0x1
.L003496ec:
	mtc0 $a0, $0
	sync.p
	tlbr
	sync.p
	mfc0 $v0, $5
	sw $v0, 0x0($a1)
	mfc0 $v1, $10
	sw $v1, 0x0($a2)
	mfc0 $v0, $2
	sw $v0, 0x0($a3)
	mfc0 $v1, $3
	sw $v1, 0x0($t0)
	jr $ra
	 daddu $v0, $a0, $zero
