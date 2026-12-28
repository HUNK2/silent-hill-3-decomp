/* FUN_0034aac8, 40 bytes.
   Kept as assembly: startup or exception entry code.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_alarm_return_user
kernel_alarm_return_user:
	mfc0 $at, $12
	addiu $k0, $zero, -28
	and $at, $at, $k0
	mtc0 $at, $12
	sync.p
	lui $k0, 0x8007
	lw $ra, 27712($k0)
	lui $k0, 0x8007
	jr $ra
	lw $sp, 27728($k0)
