/* FUN_00349608, 144 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_put_tlb_entry
kernel_put_tlb_entry:
	srl $v0, $a1, 0x18
	andi $v1, $v0, 0xf0
	addiu $v0, $zero, 0x30
	beq $v1, $v0, .L00349668
	 sltiu $v0, $v1, 0x31
	beq $v0, $zero, .L00349644
	 addiu $v0, $zero, 0x10
	beq $v1, $v0, .L00349660
	 sltiu $v0, $v1, 0x11
	beq $v0, $zero, .L00349658
	 addiu $v0, $zero, 0x20
	beq $v1, $zero, .L00349668
	 addiu $v0, $zero, -0x1
	b .L00349690
	 nop
.L00349644:
	addiu $v0, $zero, 0x50
	beq $v1, $v0, .L00349660
	 sltiu $v0, $v1, 0x51
	beq $v0, $zero, .L00349660
	 addiu $v0, $zero, 0x40
.L00349658:
	beq $v1, $v0, .L00349668
	 nop
.L00349660:
	jr $ra
	 addiu $v0, $zero, -0x1
.L00349668:
	mtc0 $a0, $5
	mtc0 $a1, $10
	mtc0 $a2, $2
	mtc0 $a3, $3
	sync.p
	tlbwr
	sync.p
	tlbp
	sync.p
	mfc0 $v0, $0
.L00349690:
	jr $ra
	 nop
