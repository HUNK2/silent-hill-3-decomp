/* FUN_001e9a10, 280 bytes.
   Kept as assembly: particle kernel with live VU registers or custom register conventions.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_wrap_position
fog_particles_wrap_position:
	lui $v1, 0x7000
	ori $v1, $v1, 0x3f00
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x50($v1)
	vsub.xyz $vf4, $vf4, $vf29
	vaddx.xz $vf6, $vf4, $vf24x
	vaddx.y $vf6, $vf4, $vf26x
	qmfc2 $t0, $vf6
	sll $t1, $t0, 0x0
	bgez $t1, .L001e9a44
	 nop
	vaddy.x $vf4, $vf4, $vf24y
	vsub.z $vf4, $vf0, $vf4
.L001e9a44:
	bltzl $t0, .L001e9a4c
	 vaddz.y $vf4, $vf4, $vf26z
.L001e9a4c:
	pexcw $t1, $t0
	bgez $t1, .L001e9a60
	 nop
	vaddy.z $vf4, $vf4, $vf24y
	vsub.x $vf4, $vf0, $vf4
.L001e9a60:
	vsubx.xz $vf6, $vf4, $vf24x
	vsub.y $vf6, $vf4, $vf26
	qmfc2 $t0, $vf6
	sll $t1, $t0, 0x0
	blez $t1, .L001e9a80
	 nop
	vsuby.x $vf4, $vf4, $vf24y
	vsub.z $vf4, $vf0, $vf4
.L001e9a80:
	blez $t0, .L001e9a90
	 nop
	vsubz.y $vf4, $vf4, $vf26z
	vadd.x $vf5, $vf0, $vf0
.L001e9a90:
	pexcw $t1, $t0
	blez $t1, .L001e9aa4
	 nop
	vsuby.z $vf4, $vf4, $vf24y
	vsub.x $vf4, $vf0, $vf4
.L001e9aa4:
	sqc2 $vf5, 0x50($v1)
	vaddx.xz $vf6, $vf4, $vf24x
	vaddx.y $vf6, $vf4, $vf26x
	vsubx.xyz $vf7, $vf6, $vf23x
	qmfc2 $t0, $vf7
	vmuly.xyz $vf6, $vf6, $vf23y
	sll $t1, $t0, 0x0
	bltzl $t1, .L001e9ac8
	 vmulx.x $vf5, $vf5, $vf6x
.L001e9ac8:
	bltzl $t0, .L001e9ad0
	 vmuly.x $vf5, $vf5, $vf6y
.L001e9ad0:
	pexcw $t1, $t0
	bltzl $t1, .L001e9adc
	 vmulz.x $vf5, $vf5, $vf6z
.L001e9adc:
	vsubx.xyz $vf6, $vf4, $vf24x
	vaddx.xyz $vf7, $vf6, $vf23x
	vsub.xyz $vf6, $vf0, $vf6
	qmfc2 $t0, $vf7
	vmuly.xyz $vf6, $vf6, $vf23y
	sll $t1, $t0, 0x0
	bgtzl $t1, .L001e9afc
	 vmulx.x $vf5, $vf5, $vf6x
.L001e9afc:
	bgtzl $t0, .L001e9b04
	 vmuly.x $vf5, $vf5, $vf6y
.L001e9b04:
	pexcw $t1, $t0
	bgtzl $t1, .L001e9b10
	 vmulz.x $vf5, $vf5, $vf6z
.L001e9b10:
	qmfc2 $t0, $vf5
	sw $t0, 0x48($v1)
	vadd.xyz $vf4, $vf4, $vf29
	sqc2 $vf4, 0x0($v1)
	jr $ra
	 nop
