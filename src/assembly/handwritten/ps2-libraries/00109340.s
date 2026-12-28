/* FUN_00109340, 256 bytes.
   Kept as assembly: startup or exception entry code.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_tlb_exception_entry
kernel_tlb_exception_entry:
	lui $k0, %hi(D_003ce040)
	addiu $k0, $k0, %lo(D_003ce040)
	sq $at, 0x10($k0)
	sq $v0, 0x20($k0)
	sq $v1, 0x30($k0)
	sq $a0, 0x40($k0)
	sq $a1, 0x50($k0)
	sq $a2, 0x60($k0)
	sq $a3, 0x70($k0)
	sq $t0, 0x80($k0)
	sq $t1, 0x90($k0)
	sq $t2, 0xa0($k0)
	sq $t3, 0xb0($k0)
	sq $t4, 0xc0($k0)
	sq $t5, 0xd0($k0)
	sq $t6, 0xe0($k0)
	sq $t7, 0xf0($k0)
	sq $s0, 0x100($k0)
	sq $s1, 0x110($k0)
	sq $s2, 0x120($k0)
	sq $s3, 0x130($k0)
	sq $s4, 0x140($k0)
	sq $s5, 0x150($k0)
	sq $s6, 0x160($k0)
	sq $s7, 0x170($k0)
	sq $t8, 0x180($k0)
	sq $t9, 0x190($k0)
	sq $gp, 0x1c0($k0)
	sq $sp, 0x1d0($k0)
	sq $s8, 0x1e0($k0)
	sq $ra, 0x1f0($k0)
	mfhi $v0
	lui $at, %hi(D_003ce240)
	sd $v0, %lo(D_003ce240)($at)
	mfhi1 $v0
	lui $at, %hi(D_003ce248)
	sd $v0, %lo(D_003ce248)($at)
	mflo $v0
	lui $at, %hi(D_003ce250)
	sd $v0, %lo(D_003ce250)($at)
	mflo1 $v0
	lui $at, %hi(D_003ce258)
	sd $v0, %lo(D_003ce258)($at)
	mfsa $v0
	lui $at, %hi(D_003ce260)
	sd $v0, %lo(D_003ce260)($at)
	mfc0 $a0, $12
	mfc0 $a1, $13
	mfc0 $a2, $14
	mfc0 $a3, $8
	lui $t0, %hi(D_003ce040)
	addiu $t0, $t0, %lo(D_003ce040)
	lui $at, %hi(D_003ce268)
	sw $a2, %lo(D_003ce268)($at)
	lui $at, %hi(D_00109440)
	addiu $at, $at, %lo(D_00109440)
	mtc0 $at, $14
	sync.p
	mfc0 $at, $12
	addiu $v0, $zero, -0x2
	and $at, $at, $v0
	mtc0 $at, $12
	sync.p
	eret
