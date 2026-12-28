/* Copy aligned 128-bit rows using the EE calling convention. The
 * matrix form snapshots all four input rows before the first store,
 * allowing the destination to overlap the source. */
static __inline__ void sh3_aligned_vector(void *dst, const void *src)
{
    __asm__ volatile ("lq $6,0(%1)\n\tsq $6,0(%0)"
                      : : "r" (dst), "r" (src) : "$6", "memory");
}

static __inline__ void sh3_aligned_matrix(void *dst, const void *src)
{
    __asm__ volatile ("lq $6,0(%1)\n\tlq $7,16(%1)\n\tlq $8,32(%1)\n\tlq $9,48(%1)\n\t"
                      "sq $6,0(%0)\n\tsq $7,16(%0)\n\tsq $8,32(%0)\n\tsq $9,48(%0)"
                      : : "r" (dst), "r" (src) : "$6", "$7", "$8", "$9", "memory");
}
