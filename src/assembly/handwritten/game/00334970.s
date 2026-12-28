/* FUN_00334970, 40 bytes.
   Kept as assembly: handwritten VU leaf kernel or VU register setup; no compiler frame.
   Labels and symbol names are derived from addresses. */
	.text
	.set noreorder
	.set noat
	.set nomacro
	.globl math_vu_rotation_multiply
math_vu_rotation_multiply:
	vmulax.xyz ACC, $vf16, $vf20x
	vmadday.xyz ACC, $vf17, $vf20y
	vmaddz.xyz $vf20, $vf18, $vf20z
	vmulax.xyz ACC, $vf16, $vf21x
	vmadday.xyz ACC, $vf17, $vf21y
	vmaddz.xyz $vf21, $vf18, $vf21z
	vmulax.xyz ACC, $vf16, $vf22x
	vmadday.xyz ACC, $vf17, $vf22y
	jr $ra
	 vmaddz.xyz $vf22, $vf18, $vf22z
