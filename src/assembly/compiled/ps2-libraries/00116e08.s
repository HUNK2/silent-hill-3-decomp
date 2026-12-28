/* FUN_00116e08, 788 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceGsSyncPath
sceGsSyncPath:
	addiu $sp, $sp, -0x10
	daddu $a1, $zero, $zero
	bne $a0, $zero, .L0011709c
	 sd $ra, 0x0($sp)
	lui $v0, 0x1000
	ori $v0, $v0, 0x9000
	lw $v1, 0x0($v0)
	andi $v1, $v1, 0x100
	beq $v1, $zero, .L00116e5c
	 lui $v1, 0x1000
	lui $a0, 0x100
	ori $v1, $v1, 0x9000
	daddu $v0, $a1, $zero
	nop
.L00116e40:
	sltu $v0, $a0, $v0
	bne $v0, $zero, .L00116f64
	 addiu $a1, $a1, 0x1
	lw $v0, 0x0($v1)
	andi $v0, $v0, 0x100
	bne $v0, $zero, .L00116e40
	 daddu $v0, $a1, $zero
.L00116e5c:
	lui $v0, 0x1000
	ori $v0, $v0, 0xa000
	lw $v1, 0x0($v0)
	andi $v1, $v1, 0x100
	beq $v1, $zero, .L00116e9c
	 lui $v1, 0x1000
	lui $a0, 0x100
	ori $v1, $v1, 0xa000
	daddu $v0, $a1, $zero
.L00116e80:
	sltu $v0, $a0, $v0
	bne $v0, $zero, .L00116f70
	 addiu $a1, $a1, 0x1
	lw $v0, 0x0($v1)
	andi $v0, $v0, 0x100
	bne $v0, $zero, .L00116e80
	 daddu $v0, $a1, $zero
.L00116e9c:
	lui $v0, 0x1000
	lui $a0, 0x1f00
	ori $v0, $v0, 0x3c00
	ori $a0, $a0, 0x3
	lw $v1, 0x0($v0)
	and $v1, $v1, $a0
	beq $v1, $zero, .L00116eec
	 lui $v1, 0x1f00
	lui $a0, 0x1000
	lui $a2, 0x100
	ori $a0, $a0, 0x3c00
	ori $v1, $v1, 0x3
	daddu $v0, $a1, $zero
.L00116ed0:
	sltu $v0, $a2, $v0
	bne $v0, $zero, .L00116f7c
	 addiu $a1, $a1, 0x1
	lw $v0, 0x0($a0)
	and $v0, $v0, $v1
	bne $v0, $zero, .L00116ed0
	 daddu $v0, $a1, $zero
.L00116eec:
	cfc2 $a2, $vi29
	andi $v0, $a2, 0x100
	beq $v0, $zero, .L00116f1c
	 lui $v1, 0x100
	daddu $v0, $a1, $zero
.L00116f00:
	sltu $v0, $v1, $v0
	bne $v0, $zero, .L00116f88
	 addiu $a1, $a1, 0x1
	cfc2 $a2, $vi29
	andi $v0, $a2, 0x100
	bne $v0, $zero, .L00116f00
	 daddu $v0, $a1, $zero
.L00116f1c:
	lui $v0, 0x1000
	ori $v0, $v0, 0x3020
	lw $v1, 0x0($v0)
	andi $v1, $v1, 0xc00
	beq $v1, $zero, .L00116f5c
	 lui $v1, 0x1000
	lui $a0, 0x100
	ori $v1, $v1, 0x3020
	daddu $v0, $a1, $zero
.L00116f40:
	sltu $v0, $a0, $v0
	bne $v0, $zero, .L00116f94
	 addiu $a1, $a1, 0x1
	lw $v0, 0x0($v1)
	andi $v0, $v0, 0xc00
	bne $v0, $zero, .L00116f40
	 daddu $v0, $a1, $zero
.L00116f5c:
	b .L00117110
	 daddu $v0, $zero, $zero
.L00116f64:
	lui $a0, %hi(D_003bbb10)
	b .L00116f9c
	 addiu $a0, $a0, %lo(D_003bbb10)
.L00116f70:
	lui $a0, %hi(D_003bbbf0)
	b .L00116f9c
	 addiu $a0, $a0, %lo(D_003bbbf0)
.L00116f7c:
	lui $a0, %hi(D_003bbc20)
	b .L00116f9c
	 addiu $a0, $a0, %lo(D_003bbc20)
.L00116f88:
	lui $a0, %hi(D_003bbc50)
	b .L00116f9c
	 addiu $a0, $a0, %lo(D_003bbc50)
.L00116f94:
	lui $a0, %hi(D_003bbc78)
	addiu $a0, $a0, %lo(D_003bbc78)
.L00116f9c:
	jal kernel_tty_printf
	 nop
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbb40)
	ori $v0, $v0, 0x9000
	addiu $a0, $a0, %lo(D_003bbb40)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbb50)
	ori $v0, $v0, 0x9030
	addiu $a0, $a0, %lo(D_003bbb50)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbb60)
	ori $v0, $v0, 0x9010
	addiu $a0, $a0, %lo(D_003bbb60)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbb70)
	ori $v0, $v0, 0x9020
	addiu $a0, $a0, %lo(D_003bbb70)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbb80)
	ori $v0, $v0, 0xa000
	addiu $a0, $a0, %lo(D_003bbb80)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbb90)
	ori $v0, $v0, 0xa030
	addiu $a0, $a0, %lo(D_003bbb90)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbba0)
	ori $v0, $v0, 0xa010
	addiu $a0, $a0, %lo(D_003bbba0)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbbb0)
	ori $v0, $v0, 0xa020
	addiu $a0, $a0, %lo(D_003bbbb0)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbbc0)
	ori $v0, $v0, 0x3c00
	addiu $a0, $a0, %lo(D_003bbbc0)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	lui $v0, 0x1000
	lui $a0, %hi(D_003bbbd8)
	ori $v0, $v0, 0x3020
	addiu $a0, $a0, %lo(D_003bbbd8)
	jal kernel_tty_printf
	 lw $a1, 0x0($v0)
	b .L00117110
	 addiu $v0, $zero, -0x1
.L0011709c:
	lui $v1, 0x1000
	lui $a1, 0x1000
	ori $v1, $v1, 0x9000
	ori $a1, $a1, 0xa000
	lw $v0, 0x0($v1)
	lui $a0, 0x1000
	lw $a2, 0x0($a1)
	ori $a0, $a0, 0x3c00
	andi $v0, $v0, 0x100
	lw $a1, 0x0($a0)
	sltu $v0, $zero, $v0
	andi $a2, $a2, 0x100
	ori $a0, $v0, 0x2
	lui $v1, 0x1f00
	movn $v0, $a0, $a2
	ori $v1, $v1, 0x3
	and $a1, $a1, $v1
	ori $a0, $v0, 0x4
	movn $v0, $a0, $a1
	cfc2 $a2, $vi29
	lui $v1, 0x1000
	andi $a2, $a2, 0x100
	ori $v1, $v1, 0x3020
	ori $a1, $v0, 0x8
	lw $a0, 0x0($v1)
	movn $v0, $a1, $a2
	ori $v1, $v0, 0x10
	andi $a0, $a0, 0xc00
	movn $v0, $v1, $a0
.L00117110:
	ld $ra, 0x0($sp)
	jr $ra
	 addiu $sp, $sp, 0x10
