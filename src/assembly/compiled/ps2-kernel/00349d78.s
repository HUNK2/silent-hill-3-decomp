/* FUN_00349d78, 172 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_set_osd_config_param
kernel_set_osd_config_param:
	lui $a1, 0x8007
	lw $v0, 0x0($a0)
	lw $v1, 0x47a8($a1)
	addiu $a2, $zero, -0x2
	andi $v0, $v0, 0x1
	addiu $a3, $zero, -0x7
	and $v1, $v1, $a2
	addiu $t0, $zero, -0x9
	or $v1, $v1, $v0
	addiu $t1, $zero, -0x11
	sw $v1, 0x47a8($a1)
	addiu $t2, $zero, -0x1fe1
	and $v1, $v1, $a3
	lui $a2, 0xffff
	lw $v0, 0x0($a0)
	ori $a2, $a2, 0x1fff
	addiu $a3, $a1, 0x47a8
	andi $v0, $v0, 0x6
	or $v1, $v1, $v0
	sw $v1, 0x47a8($a1)
	and $v1, $v1, $t0
	lw $v0, 0x0($a0)
	andi $v0, $v0, 0x8
	or $v1, $v1, $v0
	sw $v1, 0x47a8($a1)
	and $v1, $v1, $t1
	lw $v0, 0x0($a0)
	andi $v0, $v0, 0x10
	or $v1, $v1, $v0
	sw $v1, 0x47a8($a1)
	and $v1, $v1, $t2
	lw $v0, 0x0($a0)
	andi $v0, $v0, 0x1fe0
	or $v1, $v1, $v0
	sw $v1, 0x47a8($a1)
	and $v1, $v1, $a2
	lw $v0, 0x0($a0)
	andi $v0, $v0, 0xe000
	or $v1, $v1, $v0
	sw $v1, 0x47a8($a1)
	lhu $v0, 0x2($a0)
	jr $ra
	 sh $v0, 0x2($a3)
