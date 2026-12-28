/* FUN_00284a1c, 604 bytes.
   Kept as assembly: handwritten MMI image or MPEG kernel.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl texture_filter_blur_upward_row
texture_filter_blur_upward_row:
	lq $t0, 0x0($a1)
	lq $v0, 0x0($a0)
	pextlb $t1, $zero, $t0
	pextub $t2, $zero, $t0
	pextlb $t3, $zero, $v0
	pextub $t4, $zero, $v0
	addi $v1, $v1, -0x1
	beq $v1, $zero, .L00284a50
	 addi $v1, $v1, -0x1
	beq $v1, $zero, .L00284aa8
	 nop
	b .L00284b60
	 nop
.L00284a50:
	mtsah $zero, 0x1
	qfsrv $t0, $t4, $t3
	paddh $t0, $t0, $t3
	mtsah $zero, 0x7
	qfsrv $v0, $t3, $t4
	paddh $t0, $t0, $v0
	paddh $t1, $t1, $t0
	psrah $t1, $t1, 0x2
	mtsah $zero, 0x1
	qfsrv $t0, $t3, $t4
	paddh $t0, $t0, $t4
	mtsah $zero, 0x7
	qfsrv $v0, $t4, $t3
	paddh $t0, $t0, $v0
	paddh $t2, $t2, $t0
	psrah $t2, $t2, 0x2
	ppacb $t0, $t2, $t1
	sq $t0, 0x0($a2)
	addi $a0, $a0, 0x10
	addi $a1, $a1, 0x10
	jr $ra
	 addi $a2, $a2, 0x10
.L00284aa8:
	lq $t0, 0x10($a1)
	lq $v0, 0x10($a0)
	pextlb $t5, $zero, $t0
	pextub $t6, $zero, $t0
	pextlb $t7, $zero, $v0
	pextub $t8, $zero, $v0
	mtsah $zero, 0x1
	qfsrv $t0, $t4, $t3
	paddh $t0, $t0, $t3
	mtsah $zero, 0x7
	qfsrv $v0, $t3, $t8
	paddh $t0, $t0, $v0
	paddh $t1, $t1, $t0
	psrah $t1, $t1, 0x2
	mtsah $zero, 0x1
	qfsrv $t0, $t7, $t4
	paddh $t0, $t0, $t4
	mtsah $zero, 0x7
	qfsrv $v0, $t4, $t3
	paddh $t0, $t0, $v0
	paddh $t2, $t2, $t0
	psrah $t2, $t2, 0x2
	ppacb $t0, $t2, $t1
	sq $t0, 0x0($a2)
	mtsah $zero, 0x1
	qfsrv $t0, $t8, $t7
	paddh $t0, $t0, $t7
	mtsah $zero, 0x7
	qfsrv $v0, $t7, $t4
	paddh $t0, $t0, $v0
	paddh $t5, $t5, $t0
	psrah $t1, $t5, 0x2
	mtsah $zero, 0x1
	qfsrv $t0, $t3, $t8
	paddh $t0, $t0, $t8
	mtsah $zero, 0x7
	qfsrv $v0, $t8, $t7
	paddh $t0, $t0, $v0
	paddh $t6, $t6, $t0
	psrah $t2, $t6, 0x2
	ppacb $t0, $t2, $t1
	sq $t0, 0x10($a2)
	addi $a0, $a0, 0x20
	addi $a1, $a1, 0x20
	jr $ra
	 addi $a2, $a2, 0x20
.L00284b60:
	srl $t5, $t3, 0x10
	paddh $t5, $t5, $t3
	pextlh $t9, $t5, $t3
	pextlw $t9, $t1, $t9
	pcpyld $t9, $a2, $t9
.L00284b74:
	addi $a0, $a0, 0x10
	addi $a1, $a1, 0x10
	lq $t0, 0x0($a1)
	lq $v0, 0x0($a0)
	pextlb $t5, $zero, $t0
	pextub $t6, $zero, $t0
	pextlb $t7, $zero, $v0
	pextub $t8, $zero, $v0
	mtsah $zero, 0x1
	qfsrv $t0, $t4, $t3
	paddh $t0, $t0, $t3
	mtsah $zero, 0x7
	qfsrv $v0, $t3, $s0
	paddh $t0, $t0, $v0
	paddh $t1, $t1, $t0
	psrah $t1, $t1, 0x2
	mtsah $zero, 0x1
	qfsrv $t0, $t7, $t4
	paddh $t0, $t0, $t4
	mtsah $zero, 0x7
	qfsrv $v0, $t4, $t3
	paddh $t0, $t0, $v0
	paddh $t2, $t2, $t0
	psrah $t2, $t2, 0x2
	ppacb $t0, $t2, $t1
	sq $t0, 0x0($a2)
	addi $a2, $a2, 0x10
	paddh $s0, $t4, $zero
	paddh $t1, $t5, $zero
	paddh $t2, $t6, $zero
	paddh $t3, $t7, $zero
	paddh $t4, $t8, $zero
	bgtz $v1, .L00284b74
	 addi $v1, $v1, -0x1
	mtsah $zero, 0x1
	qfsrv $t0, $t4, $t3
	paddh $t0, $t0, $t3
	mtsah $zero, 0x7
	qfsrv $v0, $t3, $s0
	paddh $t0, $t0, $v0
	paddh $t1, $t1, $t0
	psrah $t1, $t1, 0x2
	mtsah $zero, 0x1
	qfsrv $t0, $t9, $t4
	paddh $t0, $t0, $t4
	mtsah $zero, 0x7
	qfsrv $v0, $t4, $t3
	paddh $t0, $t0, $v0
	paddh $t2, $t2, $t0
	psrah $t2, $t2, 0x2
	ppacb $t0, $t2, $t1
	sq $t0, 0x0($a2)
	pcpyud $t3, $t9, $t9
	mtsah $zero, 0x7
	qfsrv $t0, $zero, $t4
	srl $t2, $t9, 0x10
	dsrl32 $t1, $t9, 0x0
	paddh $t0, $t0, $t2
	paddh $t0, $t0, $t1
	psrah $t0, $t0, 0x2
	sb $t0, 0x0($t3)
	addi $a0, $a0, 0x10
	addi $a1, $a1, 0x10
	jr $ra
	 addi $a2, $a2, 0x10
