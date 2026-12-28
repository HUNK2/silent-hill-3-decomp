/* The EE vector unit first computes 1/divisor into Q. The caller
 * supplies aligned XYZW vectors. XYZ division preserves input W. */
static __inline__ void sh3_divide3(void *dst, const void *src, float divisor)
{
    __asm__ volatile ("lqc2 $vf4,0(%1)\n\tmfc1 $8,%2\n\tqmtc2 $8,$vf5\n\t"
                      "vdiv Q,$vf0w,$vf5x\n\tvwaitq\n\tvmulq.xyz $vf4,$vf4,Q\n\t"
                      "sqc2 $vf4,0(%0)" : : "r" (dst), "r" (src), "f" (divisor) : "$8", "memory");
}

static __inline__ void sh3_divide4(void *dst, const void *src, float divisor)
{
    __asm__ volatile ("lqc2 $vf4,0(%1)\n\tmfc1 $8,%2\n\tqmtc2 $8,$vf5\n\t"
                      "vdiv Q,$vf0w,$vf5x\n\tvwaitq\n\tvmulq.xyzw $vf4,$vf4,Q\n\t"
                      "sqc2 $vf4,0(%0)" : : "r" (dst), "r" (src), "f" (divisor) : "$8", "memory");
}
