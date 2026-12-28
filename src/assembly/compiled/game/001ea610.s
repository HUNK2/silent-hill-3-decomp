/* FUN_001ea610, 40 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl fog_particles_set_view_matrix
fog_particles_set_view_matrix:
	lui $v1, %hi(D_01f1a0d0)
	addiu $v1, $v1, %lo(D_01f1a0d0)
	lq $t7, 0x0($a0)
	lq $t6, 0x10($a0)
	sq $t7, 0x0($v1)
	sq $t6, 0x10($v1)
	lq $t7, 0x20($a0)
	sqc2 $vf0, 0x30($v1)
	jr $ra
	 sq $t7, 0x20($v1)
