/* FUN_00109480, 244 bytes.
   Kept as assembly: startup or exception entry code.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_resume_from_exception
kernel_resume_from_exception:
	mfc0 $at, $12
	addiu $k0, $zero, -28
	and $at, $at, $k0
	mtc0 $at, $12
	sync.p
	lui $v0, %hi(D_003ce268)
	lw $v0, %lo(D_003ce268)($v0)
	mtc0 $v0, $14
	sync.p
	lui $v0, %hi(D_003ce240)
	ld $v0, %lo(D_003ce240)($v0)
	mthi $v0
	lui $v0, %hi(D_003ce248)
	ld $v0, %lo(D_003ce248)($v0)
	mthi1 $v0
	lui $v0, %hi(D_003ce250)
	ld $v0, %lo(D_003ce250)($v0)
	mtlo $v0
	lui $v0, %hi(D_003ce258)
	ld $v0, %lo(D_003ce258)($v0)
	mtlo1 $v0
	lui $v0, %hi(D_003ce260)
	ld $v0, %lo(D_003ce260)($v0)
	mtsa $v0
	sync.p
	lui $k0, %hi(D_003ce040)
	addiu $k0, $k0, %lo(D_003ce040)
	lq $at, 16($k0)
	lq $v0, 32($k0)
	lq $v1, 48($k0)
	lq $a0, 64($k0)
	lq $a1, 80($k0)
	lq $a2, 96($k0)
	lq $a3, 112($k0)
	lq $t0, 128($k0)
	lq $t1, 144($k0)
	lq $t2, 160($k0)
	lq $t3, 176($k0)
	lq $t4, 192($k0)
	lq $t5, 208($k0)
	lq $t6, 224($k0)
	lq $t7, 240($k0)
	lq $s0, 256($k0)
	lq $s1, 272($k0)
	lq $s2, 288($k0)
	lq $s3, 304($k0)
	lq $s4, 320($k0)
	lq $s5, 336($k0)
	lq $s6, 352($k0)
	lq $s7, 368($k0)
	lq $t8, 384($k0)
	lq $t9, 400($k0)
	lq $gp, 448($k0)
	lq $sp, 464($k0)
	lq $s8, 480($k0)
	lq $ra, 496($k0)
	mfc0 $k0, $12
	ori $k0, $k0, 0x13
	mtc0 $k0, $12
	sync.p
	eret
