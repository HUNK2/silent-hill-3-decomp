/* FUN_00100008, 448 bytes.
   Kept as assembly: startup or exception entry code.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl libc_crt_entry_point
libc_crt_entry_point:
	padduw $at, $zero, $zero
	padduw $v0, $zero, $zero
	padduw $v1, $zero, $zero
	padduw $a0, $zero, $zero
	padduw $a1, $zero, $zero
	padduw $a2, $zero, $zero
	padduw $a3, $zero, $zero
	padduw $t0, $zero, $zero
	padduw $t1, $zero, $zero
	padduw $t2, $zero, $zero
	padduw $t3, $zero, $zero
	padduw $t4, $zero, $zero
	padduw $t5, $zero, $zero
	padduw $t6, $zero, $zero
	padduw $t7, $zero, $zero
	padduw $s0, $zero, $zero
	padduw $s1, $zero, $zero
	padduw $s2, $zero, $zero
	padduw $s3, $zero, $zero
	padduw $s4, $zero, $zero
	padduw $s5, $zero, $zero
	padduw $s6, $zero, $zero
	padduw $s7, $zero, $zero
	padduw $t8, $zero, $zero
	padduw $t9, $zero, $zero
	padduw $gp, $zero, $zero
	padduw $sp, $zero, $zero
	padduw $s8, $zero, $zero
	padduw $ra, $zero, $zero
	mthi $zero
	mthi1 $zero
	mtlo $zero
	mtlo1 $zero
	mtsah $zero, 0x0
	mtc1 $zero, $f0
	mtc1 $zero, $f1
	mtc1 $zero, $f2
	mtc1 $zero, $f3
	mtc1 $zero, $f4
	mtc1 $zero, $f5
	mtc1 $zero, $f6
	mtc1 $zero, $f7
	mtc1 $zero, $f8
	mtc1 $zero, $f9
	mtc1 $zero, $f10
	mtc1 $zero, $f11
	mtc1 $zero, $f12
	mtc1 $zero, $f13
	mtc1 $zero, $f14
	mtc1 $zero, $f15
	mtc1 $zero, $f16
	mtc1 $zero, $f17
	mtc1 $zero, $f18
	mtc1 $zero, $f19
	mtc1 $zero, $f20
	mtc1 $zero, $f21
	mtc1 $zero, $f22
	mtc1 $zero, $f23
	mtc1 $zero, $f24
	mtc1 $zero, $f25
	mtc1 $zero, $f26
	mtc1 $zero, $f27
	mtc1 $zero, $f28
	mtc1 $zero, $f29
	mtc1 $zero, $f30
	mtc1 $zero, $f31
	adda.s $f0, $f1
	sync.p
	ctc1 $zero, $31
	lui $v0, %hi(D_003c8b00)
	lui $v1, %hi(D_01fa0000)
	addiu $v0, $v0, %lo(D_003c8b00)
	addiu $v1, $v1, %lo(D_01fa0000)
.L0010012c:
	sq $zero, 0x0($v0)
	nop
	sltu $at, $v0, $v1
	nop
	nop
	bne $at, $zero, .L0010012c
	 addiu $v0, $v0, 0x10
	lui $a0, %hi(program_global_pointer_base)
	lui $a1, %hi(D_01fb0000)
	lui $a2, 0x5
	lui $a3, %hi(D_003c8b00)
	lui $t0, %hi(D_001001d0)
	addiu $a0, $a0, %lo(program_global_pointer_base)
	addiu $a1, $a1, %lo(D_01fb0000)
	addiu $a2, $a2, -0x100
	addiu $a3, $a3, %lo(D_003c8b00)
	addiu $t0, $t0, %lo(D_001001d0)
	or $gp, $a0, $zero
	addiu $v1, $zero, 0x3c
	syscall
	or $sp, $v0, $zero
	lui $a0, %hi(D_01fa0000)
	lui $a1, 0x1
	addiu $a0, $a0, %lo(D_01fa0000)
	addiu $a1, $a1, 0x0
	addiu $v1, $zero, 0x3d
	syscall
	jal kernel_init_system
	 nop
	jal FlushCache
	 or $a0, $zero, $zero
	ei
	lui $v0, %hi(D_003c8b00)
	addiu $v0, $v0, %lo(D_003c8b00)
	lw $a0, 0x0($v0)
	jal FUN_0012ca70
	 addiu $a1, $v0, 0x4
	j Exit
	 or $a0, $v0, $zero
