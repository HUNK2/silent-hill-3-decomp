/* FUN_001da8e0, 1884 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl matrix_invert_in_place
matrix_invert_in_place:
	addiu $sp, $sp, -0x170
	daddu $a2, $zero, $zero
	sd $ra, 0xa0($sp)
	sq $s8, 0x90($sp)
	sq $s7, 0x80($sp)
	sq $s6, 0x70($sp)
	sq $s5, 0x60($sp)
	sq $s4, 0x50($sp)
	daddu $s5, $a0, $zero
	sq $s3, 0x40($sp)
	daddu $s4, $a1, $zero
	sq $s2, 0x30($sp)
	slt $at, $zero, $s4
	sq $s1, 0x20($sp)
	sq $s0, 0x10($sp)
	beq $at, $zero, .L001da998
	 swc1 $f20, 0x0($sp)
	slti $at, $s4, 0x9
	bne $at, $zero, .L001da96c
	 addiu $a3, $s4, -0x8
	daddu $t0, $zero, $zero
.L001da934:
	addu $v1, $t0, $sp
	addiu $a2, $a2, 0x8
	addiu $t1, $v1, 0x140
	addiu $t0, $t0, 0x20
	sw $zero, 0x0($t1)
	slt $v1, $a2, $a3
	sw $zero, 0x4($t1)
	sw $zero, 0x8($t1)
	sw $zero, 0xc($t1)
	sw $zero, 0x10($t1)
	sw $zero, 0x14($t1)
	sw $zero, 0x18($t1)
	bne $v1, $zero, .L001da934
	 sw $zero, 0x1c($t1)
.L001da96c:
	nop
	slt $at, $a2, $s4
	beq $at, $zero, .L001da998
	 sll $a3, $a2, 0x2
.L001da97c:
	addu $v1, $a3, $sp
	addiu $a2, $a2, 0x1
	sw $zero, 0x140($v1)
	addiu $a3, $a3, 0x4
	slt $v1, $a2, $s4
	bne $v1, $zero, .L001da97c
	 nop
.L001da998:
	slt $at, $zero, $s4
	beq $at, $zero, .L001dae40
	 sw $zero, 0xb0($sp)
	sw $zero, 0xd0($sp)
.L001da9a8:
	mtc1 $zero, $f20
	slt $at, $zero, $s4
	beq $at, $zero, .L001daa78
	 daddu $s3, $zero, $zero
	daddu $s6, $zero, $zero
.L001da9bc:
	nop
	addu $v1, $s6, $sp
	lw $a2, 0x140($v1)
	addiu $v1, $zero, 0x1
	beq $a2, $v1, .L001daa68
	 slt $at, $zero, $s4
	beq $at, $zero, .L001daa68
	 daddu $s0, $zero, $zero
	daddu $s1, $zero, $zero
.L001da9e0:
	addu $v1, $s1, $sp
	lw $v1, 0x140($v1)
	bne $v1, $zero, .L001daa54
	 nop
	mult $v0, $s4, $s3
	sll $v0, $v0, 0x2
	addu $v0, $s5, $v0
	addu $s2, $v0, $s1
	jal float_to_double
	 lwc1 $f12, 0x0($s2)
	jal FUN_0012b148
	 daddu $a0, $v0, $zero
	daddu $s7, $v0, $zero
	jal float_to_double
	 mov.s $f12, $f20
	daddu $a0, $s7, $zero
	jal softfloat_is_double_greater_equal
	 daddu $a1, $v0, $zero
	beq $v0, $zero, .L001daa54
	 nop
	jal float_to_double
	 lwc1 $f12, 0x0($s2)
	jal FUN_0012b148
	 daddu $a0, $v0, $zero
	jal double_to_float
	 daddu $a0, $v0, $zero
	mov.s $f20, $f0
	sw $s3, 0xcc($sp)
	daddu $s8, $s0, $zero
.L001daa54:
	nop
	addiu $s0, $s0, 0x1
	slt $v1, $s0, $s4
	bne $v1, $zero, .L001da9e0
	 addiu $s1, $s1, 0x4
.L001daa68:
	addiu $s3, $s3, 0x1
	slt $v1, $s3, $s4
	bne $v1, $zero, .L001da9bc
	 addiu $s6, $s6, 0x4
.L001daa78:
	sll $a2, $s8, 0x2
	addu $a3, $a2, $sp
	lw $v1, 0x140($a3)
	addiu $v1, $v1, 0x1
	sw $v1, 0x140($a3)
	lw $v1, 0xcc($sp)
	beq $v1, $s8, .L001dabb8
	 slt $at, $zero, $s4
	beq $at, $zero, .L001dabb8
	 daddu $v1, $zero, $zero
	slti $at, $s4, 0x9
	bne $at, $zero, .L001dab68
	 addiu $t2, $s4, -0x8
	daddu $t3, $zero, $zero
	lw $a3, 0xcc($sp)
	mult $t1, $s4, $a3
	mult1 $a3, $s4, $s8
	sll $a3, $a3, 0x2
	addu $t0, $s5, $a3
	sll $a3, $t1, 0x2
	addu $t1, $s5, $a3
.L001daacc:
	nop
	addu $t4, $t1, $t3
	addu $t5, $t0, $t3
	addiu $v1, $v1, 0x8
	lwc1 $f1, 0x0($t4)
	slt $a3, $v1, $t2
	lwc1 $f0, 0x0($t5)
	addiu $t3, $t3, 0x20
	swc1 $f0, 0x0($t4)
	swc1 $f1, 0x0($t5)
	lwc1 $f1, 0x4($t4)
	lwc1 $f0, 0x4($t5)
	swc1 $f0, 0x4($t4)
	swc1 $f1, 0x4($t5)
	lwc1 $f1, 0x8($t4)
	lwc1 $f0, 0x8($t5)
	swc1 $f0, 0x8($t4)
	swc1 $f1, 0x8($t5)
	lwc1 $f1, 0xc($t4)
	lwc1 $f0, 0xc($t5)
	swc1 $f0, 0xc($t4)
	swc1 $f1, 0xc($t5)
	lwc1 $f1, 0x10($t4)
	lwc1 $f0, 0x10($t5)
	swc1 $f0, 0x10($t4)
	swc1 $f1, 0x10($t5)
	lwc1 $f1, 0x14($t4)
	lwc1 $f0, 0x14($t5)
	swc1 $f0, 0x14($t4)
	swc1 $f1, 0x14($t5)
	lwc1 $f1, 0x18($t4)
	lwc1 $f0, 0x18($t5)
	swc1 $f0, 0x18($t4)
	swc1 $f1, 0x18($t5)
	lwc1 $f1, 0x1c($t4)
	lwc1 $f0, 0x1c($t5)
	swc1 $f0, 0x1c($t4)
	bne $a3, $zero, .L001daacc
	 swc1 $f1, 0x1c($t5)
.L001dab68:
	slt $at, $v1, $s4
	beq $at, $zero, .L001dabb8
	 sll $t2, $v1, 0x2
	lw $a3, 0xcc($sp)
	mult $t1, $s4, $a3
	mult1 $a3, $s4, $s8
	sll $a3, $a3, 0x2
	addu $t0, $s5, $a3
	sll $a3, $t1, 0x2
	addu $t1, $s5, $a3
.L001dab90:
	addu $t3, $t1, $t2
	addu $t4, $t0, $t2
	addiu $v1, $v1, 0x1
	lwc1 $f1, 0x0($t3)
	slt $a3, $v1, $s4
	lwc1 $f0, 0x0($t4)
	addiu $t2, $t2, 0x4
	swc1 $f0, 0x0($t3)
	bne $a3, $zero, .L001dab90
	 swc1 $f1, 0x0($t4)
.L001dabb8:
	lw $v1, 0xd0($sp)
	daddu $t3, $zero, $zero
	addu $a3, $v1, $sp
	lw $v1, 0xcc($sp)
	sw $v1, 0x110($a3)
	mult $v1, $s4, $s8
	sw $s8, 0xe0($a3)
	lui $a3, 0x3f80
	mtc1 $a3, $f1
	sll $v1, $v1, 0x2
	addu $v1, $s5, $v1
	addu $t0, $v1, $a2
	lwc1 $f0, 0x0($t0)
	div.s $f1, $f1, $f0
	sw $a3, 0x0($t0)
	nop
	nop
	slt $at, $zero, $s4
	beq $at, $zero, .L001dacc0
	 slti $at, $s4, 0x9
	bne $at, $zero, .L001dac8c
	 addiu $t0, $s4, -0x8
	daddu $t1, $zero, $zero
.L001dac14:
	nop
	addu $t2, $v1, $t1
	lwc1 $f0, 0x0($t2)
	addiu $t3, $t3, 0x8
	slt $a3, $t3, $t0
	addiu $t1, $t1, 0x20
	mul.s $f0, $f0, $f1
	swc1 $f0, 0x0($t2)
	lwc1 $f0, 0x4($t2)
	mul.s $f0, $f0, $f1
	swc1 $f0, 0x4($t2)
	lwc1 $f0, 0x8($t2)
	mul.s $f0, $f0, $f1
	swc1 $f0, 0x8($t2)
	lwc1 $f0, 0xc($t2)
	mul.s $f0, $f0, $f1
	swc1 $f0, 0xc($t2)
	lwc1 $f0, 0x10($t2)
	mul.s $f0, $f0, $f1
	swc1 $f0, 0x10($t2)
	lwc1 $f0, 0x14($t2)
	mul.s $f0, $f0, $f1
	swc1 $f0, 0x14($t2)
	lwc1 $f0, 0x18($t2)
	mul.s $f0, $f0, $f1
	swc1 $f0, 0x18($t2)
	lwc1 $f0, 0x1c($t2)
	mul.s $f0, $f0, $f1
	bne $a3, $zero, .L001dac14
	 swc1 $f0, 0x1c($t2)
.L001dac8c:
	nop
	slt $at, $t3, $s4
	beq $at, $zero, .L001dacc0
	 sll $t1, $t3, 0x2
.L001dac9c:
	nop
	addu $t0, $v1, $t1
	lwc1 $f0, 0x0($t0)
	addiu $t3, $t3, 0x1
	slt $a3, $t3, $s4
	addiu $t1, $t1, 0x4
	mul.s $f0, $f0, $f1
	bne $a3, $zero, .L001dac9c
	 swc1 $f0, 0x0($t0)
.L001dacc0:
	slt $at, $zero, $s4
	beq $at, $zero, .L001dae18
	 daddu $t3, $zero, $zero
	addu $t2, $s5, $a2
	addiu $t4, $s4, -0x8
.L001dacd4:
	nop
	beq $t3, $s8, .L001dae04
	 mult $a3, $s4, $t3
	slt $at, $zero, $s4
	daddu $a2, $zero, $zero
	sll $t6, $a3, 0x2
	addu $a3, $t2, $t6
	lwc1 $f0, 0x0($a3)
	beq $at, $zero, .L001dae04
	 sw $zero, 0x0($a3)
	slti $at, $s4, 0x9
	bne $at, $zero, .L001dadc8
	 daddu $t1, $zero, $zero
	addu $t0, $s5, $t6
.L001dad0c:
	nop
	addu $t5, $v1, $t1
	lwc1 $f2, 0x0($t5)
	addu $t7, $t0, $t1
	addiu $a2, $a2, 0x8
	addiu $t1, $t1, 0x20
	lwc1 $f1, 0x0($t7)
	slt $a3, $a2, $t4
	mul.s $f2, $f0, $f2
	sub.s $f1, $f1, $f2
	swc1 $f1, 0x0($t7)
	lwc1 $f2, 0x4($t5)
	lwc1 $f1, 0x4($t7)
	mul.s $f2, $f0, $f2
	sub.s $f1, $f1, $f2
	swc1 $f1, 0x4($t7)
	lwc1 $f2, 0x8($t5)
	lwc1 $f1, 0x8($t7)
	mul.s $f2, $f0, $f2
	sub.s $f1, $f1, $f2
	swc1 $f1, 0x8($t7)
	lwc1 $f2, 0xc($t5)
	lwc1 $f1, 0xc($t7)
	mul.s $f2, $f0, $f2
	sub.s $f1, $f1, $f2
	swc1 $f1, 0xc($t7)
	lwc1 $f2, 0x10($t5)
	lwc1 $f1, 0x10($t7)
	mul.s $f2, $f0, $f2
	sub.s $f1, $f1, $f2
	swc1 $f1, 0x10($t7)
	lwc1 $f2, 0x14($t5)
	lwc1 $f1, 0x14($t7)
	mul.s $f2, $f0, $f2
	sub.s $f1, $f1, $f2
	swc1 $f1, 0x14($t7)
	lwc1 $f2, 0x18($t5)
	lwc1 $f1, 0x18($t7)
	mul.s $f2, $f0, $f2
	sub.s $f1, $f1, $f2
	swc1 $f1, 0x18($t7)
	lwc1 $f2, 0x1c($t5)
	lwc1 $f1, 0x1c($t7)
	mul.s $f2, $f0, $f2
	sub.s $f1, $f1, $f2
	bne $a3, $zero, .L001dad0c
	 swc1 $f1, 0x1c($t7)
.L001dadc8:
	slt $at, $a2, $s4
	beq $at, $zero, .L001dae04
	 sll $t5, $a2, 0x2
	addu $t1, $s5, $t6
.L001dadd8:
	addu $a3, $v1, $t5
	lwc1 $f2, 0x0($a3)
	addu $t0, $t1, $t5
	addiu $a2, $a2, 0x1
	addiu $t5, $t5, 0x4
	lwc1 $f1, 0x0($t0)
	mul.s $f2, $f0, $f2
	slt $a3, $a2, $s4
	sub.s $f1, $f1, $f2
	bne $a3, $zero, .L001dadd8
	 swc1 $f1, 0x0($t0)
.L001dae04:
	nop
	addiu $t3, $t3, 0x1
	slt $a2, $t3, $s4
	bne $a2, $zero, .L001dacd4
	 nop
.L001dae18:
	lw $v1, 0xd0($sp)
	addiu $v1, $v1, 0x4
	sw $v1, 0xd0($sp)
	lw $v1, 0xb0($sp)
	addiu $v1, $v1, 0x1
	sw $v1, 0xb0($sp)
	lw $v1, 0xb0($sp)
	slt $v1, $v1, $s4
	bne $v1, $zero, .L001da9a8
	 nop
.L001dae40:
	addiu $a0, $s4, -0x1
	bltz $a0, .L001db004
	 sll $a1, $a0, 0x2
	addiu $s8, $s4, -0x8
.L001dae50:
	addu $v1, $a1, $sp
	lw $a2, 0x110($v1)
	lw $a3, 0xe0($v1)
	beq $a2, $a3, .L001daff4
	 slt $at, $zero, $s4
	beq $at, $zero, .L001daff4
	 daddu $v1, $zero, $zero
	slti $at, $s4, 0x9
	bne $at, $zero, .L001dafb0
	 sll $t0, $a2, 0x2
	sll $t1, $a3, 0x2
	addu $t0, $s5, $t0
	addu $t1, $s5, $t1
.L001dae84:
	nop
	addiu $t2, $v1, 0x1
	mult $t6, $s4, $v1
	mult1 $t2, $s4, $t2
	sll $t2, $t2, 0x2
	addiu $t5, $v1, 0x2
	addu $t9, $t0, $t2
	addiu $t3, $v1, 0x3
	mult1 $t3, $s4, $t3
	addu $t2, $t1, $t2
	sll $t6, $t6, 0x2
	addiu $t4, $v1, 0x4
	addu $s6, $t0, $t6
	addu $t7, $t1, $t6
	lwc1 $f1, 0x0($s6)
	sll $t3, $t3, 0x2
	lwc1 $f0, 0x0($t7)
	addu $t6, $t1, $t3
	mult $s0, $s4, $t5
	addiu $s3, $v1, 0x6
	sll $s1, $s0, 0x2
	addu $t5, $t0, $t3
	swc1 $f0, 0x0($s6)
	addiu $t3, $v1, 0x5
	swc1 $f1, 0x0($t7)
	mult1 $t3, $s4, $t3
	lwc1 $f1, 0x0($t9)
	sll $s2, $t3, 0x2
	mult $s0, $s4, $t4
	addu $t3, $t0, $s1
	lwc1 $f0, 0x0($t2)
	addu $t4, $t1, $s1
	sll $s0, $s0, 0x2
	mult $s6, $s4, $s3
	addu $t7, $t0, $s0
	addu $s1, $t0, $s2
	addu $s0, $t1, $s0
	swc1 $f0, 0x0($t9)
	addu $s2, $t1, $s2
	swc1 $f1, 0x0($t2)
	lwc1 $f1, 0x0($t3)
	addiu $s3, $v1, 0x7
	lwc1 $f0, 0x0($t4)
	mult1 $s3, $s4, $s3
	sll $s7, $s3, 0x2
	sll $s6, $s6, 0x2
	addu $s3, $t0, $s6
	addu $t8, $t0, $s7
	addiu $v1, $v1, 0x8
	addu $s6, $t1, $s6
	addu $s7, $t1, $s7
	slt $t9, $v1, $s8
	swc1 $f0, 0x0($t3)
	swc1 $f1, 0x0($t4)
	lwc1 $f1, 0x0($t5)
	lwc1 $f0, 0x0($t6)
	swc1 $f0, 0x0($t5)
	swc1 $f1, 0x0($t6)
	lwc1 $f1, 0x0($t7)
	lwc1 $f0, 0x0($s0)
	swc1 $f0, 0x0($t7)
	swc1 $f1, 0x0($s0)
	lwc1 $f1, 0x0($s1)
	lwc1 $f0, 0x0($s2)
	swc1 $f0, 0x0($s1)
	swc1 $f1, 0x0($s2)
	lwc1 $f1, 0x0($s3)
	lwc1 $f0, 0x0($s6)
	swc1 $f0, 0x0($s3)
	swc1 $f1, 0x0($s6)
	lwc1 $f1, 0x0($t8)
	lwc1 $f0, 0x0($s7)
	swc1 $f0, 0x0($t8)
	bne $t9, $zero, .L001dae84
	 swc1 $f1, 0x0($s7)
.L001dafb0:
	slt $at, $v1, $s4
	beq $at, $zero, .L001daff4
	 sll $t0, $a2, 0x2
	sll $a2, $a3, 0x2
	addu $t0, $s5, $t0
	addu $a3, $s5, $a2
.L001dafc8:
	mult $a2, $s4, $v1
	sll $a2, $a2, 0x2
	addiu $v1, $v1, 0x1
	addu $t1, $t0, $a2
	addu $t2, $a3, $a2
	lwc1 $f1, 0x0($t1)
	slt $a2, $v1, $s4
	lwc1 $f0, 0x0($t2)
	swc1 $f0, 0x0($t1)
	bne $a2, $zero, .L001dafc8
	 swc1 $f1, 0x0($t2)
.L001daff4:
	nop
	addiu $a0, $a0, -0x1
	bgez $a0, .L001dae50
	 addiu $a1, $a1, -0x4
.L001db004:
	nop
	ld $ra, 0xa0($sp)
	lq $s8, 0x90($sp)
	lwc1 $f20, 0x0($sp)
	lq $s7, 0x80($sp)
	lq $s6, 0x70($sp)
	lq $s5, 0x60($sp)
	lq $s4, 0x50($sp)
	lq $s3, 0x40($sp)
	lq $s2, 0x30($sp)
	lq $s1, 0x20($sp)
	lq $s0, 0x10($sp)
	jr $ra
	 addiu $sp, $sp, 0x170
