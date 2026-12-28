/* FUN_00283d44, 52 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl texture_filter_double_pixels
texture_filter_double_pixels:
	srl $a1, $a1, 0x4
	addi $t0, $zero, -0x7f80
	pcpyld $t0, $t0, $t0
	pcpyh $t0, $t0
.L00283d54:
	lq $t1, 0x0($a0)
	addi $a1, $a1, -0x1
	paddb $t1, $t1, $t0
	paddb $t1, $t1, $t1
	sq $t1, 0x0($a0)
	bgtz $a1, .L00283d54
	 addi $a0, $a0, 0x10
	jr $ra
	 nop
