/* FUN_002836b0, 864 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl texture_filter_blur_signed_row
texture_filter_blur_signed_row:
	lq $t0, 0x0($a1)
	lq $v0, 0x0($a0)
	pextlb $t1, $t0, $zero
	psrah $t1, $t1, 0x8
	pextub $t2, $t0, $zero
	psrah $t2, $t2, 0x8
	lq $t0, 0x0($a2)
	pextlb $t3, $v0, $zero
	psrah $t3, $t3, 0x8
	pextub $t4, $v0, $zero
	psrah $t4, $t4, 0x8
	paddh $t3, $t3, $t1
	paddh $t4, $t4, $t2
	pextlb $v0, $t0, $zero
	psrah $v0, $v0, 0x8
	paddh $t3, $t3, $v0
	pextub $v0, $t0, $zero
	psrah $v0, $v0, 0x8
	paddh $t4, $t4, $v0
	addi $v1, $v1, -0x1
	beq $v1, $zero, .L00283718
	 addi $v1, $v1, -0x1
	beq $v1, $zero, .L00283784
	 nop
	b .L00283894
	 nop
.L00283718:
	mtsah $zero, 0x1
	qfsrv $t0, $t4, $t3
	paddh $t0, $t0, $t3
	mtsah $zero, 0x7
	qfsrv $v0, $t3, $t4
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t1
	psrah $t0, $t0, 0x3
	paddh $t1, $t1, $t0
	psrah $t1, $t1, 0x1
	mtsah $zero, 0x1
	qfsrv $t0, $t3, $t4
	paddh $t0, $t0, $t4
	mtsah $zero, 0x7
	qfsrv $v0, $t4, $t3
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t2
	psrah $t0, $t0, 0x3
	paddh $t2, $t2, $t0
	psrah $t2, $t2, 0x1
	ppacb $t0, $t2, $t1
	sq $t0, 0x0($a3)
	addi $a0, $a0, 0x10
	addi $a1, $a1, 0x10
	addi $a2, $a2, 0x10
	jr $ra
	 addi $a3, $a3, 0x10
.L00283784:
	lq $t0, 0x10($a1)
	lq $v0, 0x10($a0)
	pextlb $t5, $t0, $zero
	psrah $t5, $t5, 0x8
	pextub $t6, $t0, $zero
	psrah $t6, $t6, 0x8
	lq $t0, 0x10($a2)
	pextlb $t7, $v0, $zero
	psrah $t7, $t7, 0x8
	pextub $t8, $v0, $zero
	psrah $t8, $t8, 0x8
	paddh $t7, $t7, $t5
	paddh $t8, $t8, $t6
	pextlb $v0, $t0, $zero
	psrah $v0, $v0, 0x8
	paddh $t7, $t7, $v0
	pextub $v0, $t0, $zero
	psrah $v0, $v0, 0x8
	paddh $t8, $t8, $v0
	mtsah $zero, 0x1
	qfsrv $t0, $t4, $t3
	paddh $t0, $t0, $t3
	mtsah $zero, 0x7
	qfsrv $v0, $t3, $t8
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t1
	psrah $t0, $t0, 0x3
	paddh $t1, $t1, $t0
	psrah $t1, $t1, 0x1
	mtsah $zero, 0x1
	qfsrv $t0, $t7, $t4
	paddh $t0, $t0, $t4
	mtsah $zero, 0x7
	qfsrv $v0, $t4, $t3
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t2
	psrah $t0, $t0, 0x3
	paddh $t2, $t2, $t0
	psrah $t2, $t2, 0x1
	ppacb $t0, $t2, $t1
	sq $t0, 0x0($a3)
	mtsah $zero, 0x1
	qfsrv $t0, $t8, $t7
	paddh $t0, $t0, $t7
	mtsah $zero, 0x7
	qfsrv $v0, $t7, $t4
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t5
	psrah $t0, $t0, 0x3
	paddh $t5, $t5, $t0
	psrah $t1, $t5, 0x1
	mtsah $zero, 0x1
	qfsrv $t0, $t3, $t8
	paddh $t0, $t0, $t8
	mtsah $zero, 0x7
	qfsrv $v0, $t8, $t7
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t6
	psrah $t0, $t0, 0x3
	paddh $t6, $t6, $t0
	psrah $t2, $t6, 0x1
	ppacb $t0, $t2, $t1
	sq $t0, 0x10($a3)
	addi $a0, $a0, 0x20
	addi $a1, $a1, 0x20
	addi $a2, $a2, 0x20
	jr $ra
	 addi $a3, $a3, 0x20
.L00283894:
	srl $t5, $t3, 0x10
	paddh $t5, $t5, $t3
	pextlh $t9, $t5, $t3
	pextlw $t9, $t1, $t9
	pcpyld $t9, $a3, $t9
.L002838a8:
	addi $a0, $a0, 0x10
	addi $a1, $a1, 0x10
	addi $a2, $a2, 0x10
	lq $t0, 0x0($a1)
	lq $v0, 0x0($a0)
	pextlb $t5, $t0, $zero
	psrah $t5, $t5, 0x8
	pextub $t6, $t0, $zero
	psrah $t6, $t6, 0x8
	lq $t0, 0x0($a2)
	pextlb $t7, $v0, $zero
	psrah $t7, $t7, 0x8
	pextub $t8, $v0, $zero
	psrah $t8, $t8, 0x8
	paddh $t7, $t7, $t5
	paddh $t8, $t8, $t6
	pextlb $v0, $t0, $zero
	psrah $v0, $v0, 0x8
	paddh $t7, $t7, $v0
	pextub $v0, $t0, $zero
	psrah $v0, $v0, 0x8
	paddh $t8, $t8, $v0
	mtsah $zero, 0x1
	qfsrv $t0, $t4, $t3
	paddh $t0, $t0, $t3
	mtsah $zero, 0x7
	qfsrv $v0, $t3, $s0
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t1
	psrah $t0, $t0, 0x3
	paddh $t1, $t1, $t0
	psrah $t1, $t1, 0x1
	mtsah $zero, 0x1
	qfsrv $t0, $t7, $t4
	paddh $t0, $t0, $t4
	mtsah $zero, 0x7
	qfsrv $v0, $t4, $t3
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t2
	psrah $t0, $t0, 0x3
	paddh $t2, $t2, $t0
	psrah $t2, $t2, 0x1
	ppacb $t0, $t2, $t1
	sq $t0, 0x0($a3)
	addi $a3, $a3, 0x10
	paddh $s0, $t4, $zero
	paddh $t1, $t5, $zero
	paddh $t2, $t6, $zero
	paddh $t3, $t7, $zero
	paddh $t4, $t8, $zero
	bgtz $v1, .L002838a8
	 addi $v1, $v1, -0x1
	mtsah $zero, 0x1
	qfsrv $t0, $t4, $t3
	paddh $t0, $t0, $t3
	mtsah $zero, 0x7
	qfsrv $v0, $t3, $s0
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t1
	psrah $t0, $t0, 0x3
	paddh $t1, $t1, $t0
	psrah $t1, $t1, 0x1
	mtsah $zero, 0x1
	qfsrv $t0, $t9, $t4
	paddh $t0, $t0, $t4
	mtsah $zero, 0x7
	qfsrv $v0, $t4, $t3
	paddh $t0, $t0, $v0
	psubh $t0, $t0, $t2
	psrah $t0, $t0, 0x3
	paddh $t2, $t2, $t0
	psrah $t2, $t2, 0x1
	ppacb $t0, $t2, $t1
	sq $t0, 0x0($a3)
	pcpyud $t3, $t9, $t9
	mtsah $zero, 0x7
	qfsrv $t0, $zero, $t4
	srl $t2, $t9, 0x10
	dsrl32 $t1, $t9, 0x0
	paddh $t0, $t0, $t2
	psubh $t0, $t0, $t1
	psrah $t0, $t0, 0x3
	paddh $t0, $t0, $t1
	psrah $t0, $t0, 0x1
	sb $t0, 0x0($t3)
	addi $a0, $a0, 0x10
	addi $a1, $a1, 0x10
	addi $a2, $a2, 0x10
	jr $ra
	 addi $a3, $a3, 0x10
