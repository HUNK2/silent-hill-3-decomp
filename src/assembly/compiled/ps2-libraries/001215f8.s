/* FUN_001215f8, 260 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceVu0ViewScreenMatrix
sceVu0ViewScreenMatrix:
	addiu $sp, $sp, -0xa0
	neg.s $f0, $f17
	swc1 $f20, 0x60($sp)
	neg.s $f20, $f18
	lwc1 $f1, 0xa0($sp)
	swc1 $f21, 0x68($sp)
	add.s $f0, $f0, $f18
	mul.s $f21, $f1, $f19
	sd $s0, 0x40($sp)
	mul.s $f20, $f20, $f19
	daddu $s0, $a0, $zero
	mul.s $f17, $f17, $f1
	swc1 $f26, 0x90($sp)
	neg.s $f19, $f19
	swc1 $f25, 0x88($sp)
	mul.s $f21, $f21, $f0
	swc1 $f24, 0x80($sp)
	add.s $f20, $f20, $f17
	swc1 $f23, 0x78($sp)
	add.s $f19, $f19, $f1
	swc1 $f22, 0x70($sp)
	mov.s $f22, $f12
	mov.s $f24, $f13
	mov.s $f23, $f14
	mov.s $f26, $f15
	nop
	nop
	div.s $f21, $f21, $f19
	nop
	nop
	div.s $f20, $f20, $f19
	sd $ra, 0x50($sp)
	jal sceVu0UnitMatrix
	 mov.s $f25, $f16
	lui $at, 0x3f80
	mtc1 $at, $f0
	daddu $a0, $sp, $zero
	swc1 $f22, 0x14($s0)
	swc1 $f22, 0x0($s0)
	sw $zero, 0x28($s0)
	sw $zero, 0x3c($s0)
	swc1 $f0, 0x2c($s0)
	jal sceVu0UnitMatrix
	 swc1 $f0, 0x38($s0)
	daddu $a0, $s0, $zero
	swc1 $f24, 0x0($sp)
	swc1 $f23, 0x14($sp)
	daddu $a1, $sp, $zero
	swc1 $f21, 0x28($sp)
	daddu $a2, $a0, $zero
	swc1 $f26, 0x30($sp)
	swc1 $f25, 0x34($sp)
	jal sceVu0MulMatrix
	 swc1 $f20, 0x38($sp)
	ld $ra, 0x50($sp)
	ld $s0, 0x40($sp)
	lwc1 $f26, 0x90($sp)
	lwc1 $f25, 0x88($sp)
	lwc1 $f24, 0x80($sp)
	lwc1 $f23, 0x78($sp)
	lwc1 $f22, 0x70($sp)
	lwc1 $f21, 0x68($sp)
	lwc1 $f20, 0x60($sp)
	jr $ra
	 addiu $sp, $sp, 0xa0
