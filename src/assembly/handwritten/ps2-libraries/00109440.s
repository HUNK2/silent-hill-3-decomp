/* FUN_00109440, 28 bytes.
   Kept as assembly: startup or exception entry code.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl kernel_call_tlb_handler
kernel_call_tlb_handler:
	lui $at, %hi(D_00349900)
	lw $at, %lo(D_00349900)($at)
	lui $sp, %hi(D_003ce040)
	jalr $at
	addiu $sp, $sp, %lo(D_003ce040)
	addiu $v1, $zero, -84
	syscall
