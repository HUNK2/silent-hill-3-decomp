/* FUN_0019e6c0, 64 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl collision_polygon_plane
collision_polygon_plane:
	addiu $v1, $a0, 0x10
	lqc2 $vf4, 0x0($v1)
	lqc2 $vf5, 0x10($v1)
	lqc2 $vf6, 0x20($v1)
	vsub.xyzw $vf7, $vf5, $vf4
	vsub.xyzw $vf5, $vf6, $vf5
	vsub.w $vf6, $vf6, $vf6
	vopmula.xyz ACC, $vf5, $vf7
	vopmsub.xyz $vf6, $vf7, $vf5
	vmul.xyz $vf4, $vf6, $vf4
	vaddy.x $vf4, $vf4, $vf4y
	vaddz.x $vf4, $vf4, $vf4z
	vsub.w $vf6, $vf6, $vf6
	vsubx.w $vf6, $vf6, $vf4x
	jr $ra
	 sqc2 $vf6, 0x0($a1)
