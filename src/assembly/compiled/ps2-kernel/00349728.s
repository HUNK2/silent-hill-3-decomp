/* FUN_00349728, 76 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_probe_tlb_entry
kernel_probe_tlb_entry:
	mtc0 $a0, $10
	sync.p
	tlbp
	sync.p
	mfc0 $a0, $0
	bgez $a0, .L0034974c
	 nop
	b .L0034976c
	 addiu $a0, $zero, -0x1
.L0034974c:
	tlbr
	sync.p
	mfc0 $v0, $5
	sw $v0, 0x0($a1)
	mfc0 $v1, $2
	sw $v1, 0x0($a2)
	mfc0 $v0, $3
	sw $v0, 0x0($a3)
.L0034976c:
	jr $ra
	 daddu $v0, $a0, $zero
