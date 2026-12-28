/* FUN_001001d0, 8 bytes.
   Kept as assembly: startup or exception entry code.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_thread_exit_stub
kernel_thread_exit_stub:
	addiu $v1, $zero, 35
	syscall
