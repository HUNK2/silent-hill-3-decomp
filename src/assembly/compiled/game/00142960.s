/* FUN_00142960, 152 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl effect_project_textured_point
effect_project_textured_point:
	lqc2 $vf24, 0x0($a2)
	lqc2 $vf25, 0x10($a2)
	lqc2 $vf26, 0x20($a2)
	lqc2 $vf27, 0x30($a2)
	lqc2 $vf28, 0x0($a3)
	lqc2 $vf29, 0x10($a3)
	lqc2 $vf30, 0x20($a3)
	lqc2 $vf31, 0x30($a3)
	lui $v1, 0x3
	ori $a2, $zero, 0x8000
	ori $v1, $v1, 0xffff
	lqc2 $vf3, 0x0($a1)
	lqc2 $vf4, 0x0($t0)
	vmulax.xyzw ACC, $vf28, $vf4x
	vmadday.xyzw ACC, $vf29, $vf4y
	vmaddaz.xyzw ACC, $vf30, $vf4z
	vmaddw.xyzw $vf7, $vf31, $vf0w
	vclipw.xyz $vf7, $vf7w
	vmulax.xyzw ACC, $vf24, $vf4x
	vmadday.xyzw ACC, $vf25, $vf4y
	vmaddaz.xyzw ACC, $vf26, $vf4z
	vmaddw.xyzw $vf5, $vf27, $vf0w
	vdiv Q, $vf0w, $vf5w
	vwaitq
	vmulq.xy $vf3, $vf3, Q
	vaddq.z $vf3, $vf0, Q
	sqc2 $vf3, 0x0($a1)
	vmulq.xyz $vf5, $vf5, Q
	vftoi4.xyz $vf6, $vf5
	vsubw.w $vf6, $vf0, $vf0w
	cfc2 $t1, $vi18
	and $t1, $v1, $t1
	beq $t1, $zero, .L001429f0
	 nop
	ctc2 $a2, $vi1
	vmfir.w $vf6, $vi1
.L001429f0:
	jr $ra
	 sqc2 $vf6, 0x0($a0)
