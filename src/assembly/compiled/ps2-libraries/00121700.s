/* FUN_00121700, 400 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0DropShadowMatrix
sceVu0DropShadowMatrix:
	mov.s $f16, $f12
	beq $a2, $zero, .L001217b0
	 mov.s $f15, $f13
	lwc1 $f1, 0x0($a1)
	lwc1 $f2, 0x4($a1)
	mul.s $f9, $f16, $f1
	lwc1 $f3, 0x8($a1)
	mul.s $f10, $f15, $f2
	lui $at, 0x3f80
	mtc1 $at, $f5
	mul.s $f6, $f14, $f3
	swc1 $f16, 0xc($a0)
	neg.s $f7, $f1
	swc1 $f15, 0x1c($a0)
	add.s $f0, $f9, $f10
	swc1 $f14, 0x2c($a0)
	neg.s $f4, $f2
	swc1 $f7, 0x30($a0)
	neg.s $f8, $f3
	add.s $f0, $f0, $f6
	swc1 $f4, 0x34($a0)
	mul.s $f7, $f15, $f1
	mul.s $f4, $f16, $f2
	swc1 $f8, 0x38($a0)
	sub.s $f0, $f5, $f0
	mul.s $f1, $f14, $f1
	swc1 $f7, 0x10($a0)
	mul.s $f2, $f14, $f2
	swc1 $f4, 0x4($a0)
	sub.s $f5, $f0, $f5
	add.s $f9, $f9, $f0
	swc1 $f1, 0x20($a0)
	add.s $f10, $f10, $f0
	swc1 $f2, 0x24($a0)
	add.s $f6, $f6, $f0
	swc1 $f5, 0x3c($a0)
	mul.s $f0, $f16, $f3
	swc1 $f9, 0x0($a0)
	mul.s $f3, $f15, $f3
	swc1 $f10, 0x14($a0)
	swc1 $f6, 0x28($a0)
	swc1 $f0, 0x8($a0)
	jr $ra
	 swc1 $f3, 0x18($a0)
.L001217b0:
	lwc1 $f2, 0x0($a1)
	lwc1 $f4, 0x4($a1)
	mul.s $f5, $f16, $f2
	lwc1 $f7, 0x8($a1)
	mul.s $f6, $f15, $f4
	lui $at, 0xbf80
	mtc1 $at, $f1
	mul.s $f8, $f14, $f7
	sw $zero, 0xc($a0)
	neg.s $f9, $f2
	sw $zero, 0x1c($a0)
	add.s $f0, $f5, $f6
	sw $zero, 0x2c($a0)
	mul.s $f10, $f14, $f4
	neg.s $f11, $f4
	add.s $f0, $f0, $f8
	mul.s $f3, $f15, $f2
	mul.s $f12, $f16, $f7
	nop
	nop
	div.s $f1, $f1, $f0
	sub.s $f5, $f5, $f0
	sub.s $f6, $f6, $f0
	sub.s $f8, $f8, $f0
	mul.s $f13, $f15, $f7
	neg.s $f0, $f0
	mul.s $f2, $f14, $f2
	mul.s $f4, $f16, $f4
	neg.s $f7, $f7
	mul.s $f0, $f1, $f0
	mul.s $f5, $f1, $f5
	mul.s $f3, $f1, $f3
	mul.s $f2, $f1, $f2
	swc1 $f0, 0x3c($a0)
	mul.s $f9, $f1, $f9
	swc1 $f5, 0x0($a0)
	mul.s $f4, $f1, $f4
	swc1 $f3, 0x10($a0)
	mul.s $f6, $f1, $f6
	swc1 $f2, 0x20($a0)
	mul.s $f10, $f1, $f10
	swc1 $f9, 0x30($a0)
	mul.s $f11, $f1, $f11
	swc1 $f4, 0x4($a0)
	mul.s $f12, $f1, $f12
	swc1 $f6, 0x14($a0)
	mul.s $f13, $f1, $f13
	swc1 $f10, 0x24($a0)
	mul.s $f8, $f1, $f8
	swc1 $f11, 0x34($a0)
	mul.s $f1, $f1, $f7
	swc1 $f12, 0x8($a0)
	swc1 $f13, 0x18($a0)
	swc1 $f8, 0x28($a0)
	jr $ra
	 swc1 $f1, 0x38($a0)
