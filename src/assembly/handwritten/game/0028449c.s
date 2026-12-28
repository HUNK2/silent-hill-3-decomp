/* FUN_0028449c, 192 bytes.
   Kept as assembly: handwritten MMI image or MPEG kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl texture_filter_blur_contrast
texture_filter_blur_contrast:
	addi $sp, $sp, -0x90
	sq $s0, 0x0($sp)
	sq $s1, 0x10($sp)
	sq $s2, 0x20($sp)
	sq $s3, 0x30($sp)
	sq $s4, 0x40($sp)
	sq $k1, 0x50($sp)
	sq $s6, 0x60($sp)
	sq $s5, 0x70($sp)
	sq $ra, 0x80($sp)
	add $s1, $zero, $a0
	add $s2, $zero, $a1
	add $s3, $zero, $a2
	addi $s4, $a3, -0x3
	add $a3, $s2, $s3
	add $a1, $a0, $s3
	add $a2, $a1, $s3
	srl $s3, $s3, 0x4
	pnor $k1, $zero, $zero
	psrlh $k1, $k1, 0x8
	pcpyh $s5, $t0
	pcpyld $s5, $s5, $s5
	pcpyh $s6, $t1
	pcpyld $s6, $s6, $s6
.L002844fc:
	jal texture_filter_blur_contrast_row
	 add $v1, $zero, $s3
	bgtz $s4, .L002844fc
	 addi $s4, $s4, -0x1
	add $s4, $zero, $a1
	add $a2, $zero, $s1
	jal texture_filter_blur_contrast_row
	 add $v1, $zero, $s3
	add $a0, $zero, $s4
	add $a3, $zero, $s2
	add $a1, $zero, $s1
	jal texture_filter_blur_contrast_row
	 add $v1, $zero, $s3
	lq $ra, 0x80($sp)
	lq $s0, 0x0($sp)
	lq $s1, 0x10($sp)
	lq $s2, 0x20($sp)
	lq $s3, 0x30($sp)
	lq $s4, 0x40($sp)
	lq $k1, 0x50($sp)
	lq $s6, 0x60($sp)
	lq $s5, 0x70($sp)
	jr $ra
	 addi $sp, $sp, 0x90
