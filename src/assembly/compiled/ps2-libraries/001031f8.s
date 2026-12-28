/* FUN_001031f8, 172 bytes.
   Temporary assembly: still a C target. Not decompiled.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl sceSifWriteBackDCache
sceSifWriteBackDCache:
	lui $t9, 0xffff
	ori $t9, $t9, 0xffc0
	blez $a1, .L0010329c
	 addu $t2, $a0, $a1
	and $t0, $a0, $t9
	addiu $t2, $t2, -0x1
	and $t1, $t2, $t9
	subu $t2, $t1, $t0
	srl $t3, $t2, 0x6
	addiu $t3, $t3, 0x1
	andi $t1, $t3, 0x7
	beq $t1, $zero, .L00103248
	 srl $t2, $t3, 0x3
.L0010322c:
	sync.l
	cache 0x18, 0x0($t0)
	sync.l
	addiu $t1, $t1, -0x1
	nop
	bgtz $t1, .L0010322c
	 addiu $t0, $t0, 0x40
.L00103248:
	beq $t2, $zero, .L0010329c
.L0010324c:
	 addiu $t2, $t2, -0x1
	sync.l
	cache 0x18, 0x0($t0)
	sync.l
	cache 0x18, 0x40($t0)
	sync.l
	cache 0x18, 0x80($t0)
	sync.l
	cache 0x18, 0xc0($t0)
	sync.l
	cache 0x18, 0x100($t0)
	sync.l
	cache 0x18, 0x140($t0)
	sync.l
	cache 0x18, 0x180($t0)
	sync.l
	cache 0x18, 0x1c0($t0)
	sync.l
	bgtz $t2, .L0010324c
	 addiu $t0, $t0, 0x200
.L0010329c:
	jr $ra
	 nop
