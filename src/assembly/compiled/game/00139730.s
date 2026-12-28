/* FUN_00139730, 72 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl draw_packet_add_external
draw_packet_add_external:
	lui $at, %hi(draw_packet_current_header)
	lw $a3, %lo(draw_packet_current_header)($at)
	dsll32 $v0, $a0, 0x4
	dsrl32 $v0, $v0, 0x4
	sw $v0, 0x4($a3)
	sw $a1, 0x8($a3)
	sb $a2, 0xe($a3)
	addiu $v0, $zero, 0x50
	sb $v0, 0xf($a3)
	dsll32 $v1, $a0, 0x4
	dsrl32 $v1, $v1, 0x4
	lui $v0, 0x2000
	or $v0, $v1, $v0
	lhu $v0, 0x2($v0)
	sh $v0, 0x0($a3)
	sh $v0, 0xc($a3)
	j draw_packet_insert
	 nop
