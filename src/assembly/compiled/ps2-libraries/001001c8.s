/* FUN_001001c8, 8 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl libc_exit_with_zero
libc_exit_with_zero:
	j Exit
	 or $a0, $zero, $zero
