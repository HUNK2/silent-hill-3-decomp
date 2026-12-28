/* FUN_00349698, 60 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_set_tlb_entry
kernel_set_tlb_entry:
	sltiu $v0, $a0, 0x30
	beq $v0, $zero, .L003496cc
	 addiu $v0, $zero, -0x1
	mtc0 $a0, $0
	mtc0 $a1, $5
	mtc0 $a2, $10
	mtc0 $a3, $2
	mtc0 $t0, $3
	sync.p
	tlbwi
	sync.p
	jr $ra
	 daddu $v0, $a0, $zero
.L003496cc:
	jr $ra
	 nop
