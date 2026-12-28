/* Aligned EE vectors for the GNU toolchain. Inputs are read before
 * stores. The XYZ forms take W unchanged from the first vector. */
static __inline__ void sh3_gvec_scale3(void *dst, const void *src, float scale)
{
    __asm__ volatile ("lqc2 $vf4,0(%1)\n\tmfc1 $8,%2\n\tqmtc2 $8,$vf5\n\t"
                      "vmulx.xyz $vf4,$vf4,$vf5x\n\tsqc2 $vf4,0(%0)"
                      : : "r" (dst), "r" (src), "f" (scale) : "$8", "memory");
}

static __inline__ void sh3_gvec_scale4(void *dst, const void *src, float scale)
{
    __asm__ volatile ("lqc2 $vf4,0(%1)\n\tmfc1 $8,%2\n\tqmtc2 $8,$vf5\n\t"
                      "vmulx.xyzw $vf6,$vf4,$vf5x\n\tsqc2 $vf6,0(%0)"
                      : : "r" (dst), "r" (src), "f" (scale) : "$8", "memory");
}

/* The primary vector has coefficient t and the secondary has 1-t. */
static __inline__ void sh3_gvec_mix3(void *dst, const void *primary, const void *secondary, float t)
{
    __asm__ volatile ("lqc2 $vf4,0(%1)\n\tlqc2 $vf5,0(%2)\n\tmfc1 $8,%3\n\tqmtc2 $8,$vf6\n\t"
                      "vmove.w $vf9,$vf4\n\tvaddw.x $vf7,$vf0,$vf0w\n\tvsub.x $vf8,$vf7,$vf6\n\t"
                      "vmulax.xyz ACC,$vf4,$vf6x\n\tvmaddx.xyz $vf9,$vf5,$vf8x\n\tsqc2 $vf9,0(%0)"
                      : : "r" (dst), "r" (primary), "r" (secondary), "f" (t) : "$8", "memory");
}

static __inline__ void sh3_gvec_mix4(void *dst, const void *primary, const void *secondary, float t)
{
    __asm__ volatile ("lqc2 $vf4,0(%1)\n\tlqc2 $vf5,0(%2)\n\tmfc1 $8,%3\n\tqmtc2 $8,$vf6\n\t"
                      "vaddw.x $vf7,$vf0,$vf0w\n\tvsub.x $vf8,$vf7,$vf6\n\t"
                      "vmulax.xyzw ACC,$vf4,$vf6x\n\tvmaddx.xyzw $vf9,$vf5,$vf8x\n\tsqc2 $vf9,0(%0)"
                      : : "r" (dst), "r" (primary), "r" (secondary), "f" (t) : "$8", "memory");
}

static __inline__ void sh3_gvec_clamp4(void *dst, const void *src, float low, float high)
{
    __asm__ volatile ("mfc1 $8,%2\n\tmfc1 $9,%3\n\tlqc2 $vf6,0(%1)\n\t"
                      "qmtc2 $8,$vf4\n\tqmtc2 $9,$vf5\n\tvmaxx.xyzw $vf6,$vf6,$vf4x\n\t"
                      "vminix.xyzw $vf6,$vf6,$vf5x\n\tsqc2 $vf6,0(%0)"
                      : : "r" (dst), "r" (src), "f" (low), "f" (high) : "$8", "$9", "memory");
}
