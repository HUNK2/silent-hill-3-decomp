/* Aligned 4x4 matrices for the EE GNU toolchain. The homogeneous
 * coordinate is the W lane. The final column holds translation. */
static __inline__ void sh3_gmatrix_identity(void *out)
{
    __asm__ volatile ("vsub.xyzw $vf4,$vf0,$vf0\n\tvadd.w $vf4,$vf4,$vf0\n\t"
                      "vmr32.xyzw $vf5,$vf4\n\tvmr32.xyzw $vf6,$vf5\n\tvmr32.xyzw $vf7,$vf6\n\t"
                      "sqc2 $vf4,48(%0)\n\tsqc2 $vf5,32(%0)\n\tsqc2 $vf6,16(%0)\n\tsqc2 $vf7,0(%0)"
                      : : "r" (out) : "memory");
}

static __inline__ void sh3_gmatrix_translate(void *out, const void *m, const void *offset)
{
    __asm__ volatile ("lqc2 $vf4,0(%2)\n\tlqc2 $vf5,48(%1)\n\t"
                      "lq $7,0(%1)\n\tlq $8,16(%1)\n\tlq $9,32(%1)\n\tvadd.xyz $vf5,$vf5,$vf4\n\t"
                      "sq $7,0(%0)\n\tsq $8,16(%0)\n\tsq $9,32(%0)\n\tsqc2 $vf5,48(%0)"
                      : : "r" (out), "r" (m), "r" (offset) : "$7", "$8", "$9", "memory");
}

/* Inverse of a rigid affine transform. The three basis columns must
 * be orthonormal. Keep the translation column's homogeneous coordinate
 * when negating the translation in the transposed basis. */
static __inline__ void sh3_gmatrix_inverse(void *out, const void *m)
{
    __asm__ volatile ("lq $8,0(%1)\n\tlq $9,16(%1)\n\tlq $10,32(%1)\n\tlqc2 $vf4,48(%1)\n\t"
                      "vmove.xyzw $vf5,$vf4\n\tvsub.xyz $vf4,$vf4,$vf4\n\t"
                      "vmove.xyzw $vf9,$vf4\n\tqmfc2 $11,$vf4\n\t"
                      "pextlw $12,$9,$8\n\tpextuw $13,$9,$8\n\tpextlw $14,$11,$10\n\tpextuw $15,$11,$10\n\t"
                      "pcpyld $8,$14,$12\n\tpcpyud $9,$12,$14\n\tpcpyld $10,$15,$13\n\t"
                      "qmtc2 $8,$vf6\n\tqmtc2 $9,$vf7\n\tqmtc2 $10,$vf8\n\t"
                      "vmulax.xyz ACC,$vf6,$vf5x\n\tvmadday.xyz ACC,$vf7,$vf5y\n\t"
                      "vmaddz.xyz $vf4,$vf8,$vf5z\n\tvsub.xyz $vf4,$vf9,$vf4\n\t"
                      "sq $8,0(%0)\n\tsq $9,16(%0)\n\tsq $10,32(%0)\n\tsqc2 $vf4,48(%0)"
                      : : "r" (out), "r" (m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
