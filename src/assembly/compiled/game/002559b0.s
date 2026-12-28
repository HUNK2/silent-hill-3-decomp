/* FUN_002559b0, 188 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl room_draw_room_197_set_strip_layer
room_draw_room_197_set_strip_layer:
	lui $a1, %hi(room_draw_layer_1)
	lui $v0, 0x3d99
	addiu $a1, $a1, %lo(room_draw_layer_1)
	addiu $a0, $zero, 0x1
	sb $a0, 0x1($a1)
	ori $v1, $v0, 0x999a
	sb $a0, 0x2($a1)
	lui $v0, 0x4000
	sw $zero, 0x60($a1)
	mtc1 $v0, $f0
	sw $v1, 0x64($a1)
	lui $at, %hi(event_flags_704)
	sw $v0, 0x68($a1)
	addiu $v0, $zero, 0x5a
	sw $v0, 0x50($a1)
	addiu $v0, $zero, 0x82
	sw $v0, 0x58($a1)
	sw $v0, 0x54($a1)
	sb $a0, 0x1($a1)
	lw $v0, %lo(event_flags_704)($at)
	srl $v0, $v0, 0x1
	andi $v0, $v0, 0x1
	beq $v0, $zero, .L00255a44
	 addiu $v1, $zero, 0x42
	addiu $v0, $zero, 0x3c
	addiu $v1, $zero, 0x42
	dsll32 $a0, $v0, 0x0
	sd $v1, 0x48($a1)
	addiu $v0, $zero, 0x62
	addiu $v1, $zero, 0x84
	or $a0, $v0, $a0
	sd $a0, 0x40($a1)
	lui $v0, 0x4040
	sw $v1, 0x5c($a1)
	b .L00255a68
	 sw $v0, 0x68($a1)
	addiu $v1, $zero, 0x42
.L00255a44:
	addiu $v0, $zero, 0x80
	sd $v1, 0x48($a1)
	dsll32 $a0, $v0, 0x0
	addiu $v1, $zero, 0x62
	addiu $v0, $zero, 0x7c
	or $v1, $v1, $a0
	sd $v1, 0x40($a1)
	sw $v0, 0x5c($a1)
	swc1 $f0, 0x68($a1)
.L00255a68:
	jr $ra
	 addiu $v0, $zero, 0x1
