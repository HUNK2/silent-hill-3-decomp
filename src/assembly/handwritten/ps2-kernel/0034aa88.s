/* FUN_0034aa88, 60 bytes.
   Kept as assembly: startup or exception entry code.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_alarm_call_user
kernel_alarm_call_user:
	lui $k0, 0x8007
	sw $ra, 0x6c40($k0)
	lui $k0, 0x8007
	sw $sp, 0x6c50($k0)
	mtc0 $a0, $14
	sync.p
	daddu $v1, $a1, $zero
	daddu $a0, $a2, $zero
	daddu $a1, $a3, $zero
	daddu $a2, $t0, $zero
	mfc0 $k0, $12
	ori $k0, $k0, 0x12
	mtc0 $k0, $12
	sync.p
	eret
