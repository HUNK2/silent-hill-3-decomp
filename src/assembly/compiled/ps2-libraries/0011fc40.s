/* FUN_0011fc40, 24 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceGifPkOpenGifTag
sceGifPkOpenGifTag:
	lw $v0, 0x0($a0)
	addiu $v1, $v0, 0x10
	sq $a1, 0x0($v0)
	sw $v1, 0x0($a0)
	jr $ra
	 sw $v0, 0xc($a0)
