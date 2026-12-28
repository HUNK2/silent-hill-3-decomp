/* FUN_0010967c, 32 bytes.
   Kept as assembly: startup or exception entry code.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_dispatch_exception
kernel_dispatch_exception:
	andi $v0, $a1, 0x7c
	lui $at, 0x35
	addu $at, $at, $v0
	lw $at, -26360($at)
	lui $sp, %hi(D_003ce040)
	jalr $at
	addiu $sp, $sp, %lo(D_003ce040)
	break 0x3ff, 0x3ff
