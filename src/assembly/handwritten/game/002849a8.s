/* FUN_002849a8, 116 bytes.
   Kept as assembly: handwritten MMI image or MPEG kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl texture_filter_blur_upward
texture_filter_blur_upward:
	sub $t1, $a2, $a3
	srl $s1, $a1, 0x4
	mult $s1, $t1
	add $t0, $zero, $a1
	add $a1, $a0, $t0
	addi $sp, $sp, -0x30
	sq $s0, 0x0($sp)
	sq $s1, 0x10($sp)
	sq $ra, 0x20($sp)
	mflo $v0
	addi $v0, $v0, -0x1
.L002849d4:
	lq $v1, 0x0($a1)
	addi $a1, $a1, 0x10
	sq $v1, 0x0($a0)
	addi $a0, $a0, 0x10
	bgtz $v0, .L002849d4
	 addi $v0, $v0, -0x1
	add $a2, $zero, $a0
	add $a0, $zero, $a1
	add $a1, $a1, $t0
.L002849f8:
	jal texture_filter_blur_upward_row
	 add $v1, $zero, $s1
	bgtz $a3, .L002849f8
	 addi $a3, $a3, -0x1
	lq $ra, 0x20($sp)
	lq $s0, 0x0($sp)
	lq $s1, 0x10($sp)
	jr $ra
	 addi $sp, $sp, 0x30
