/* Full unsigned 32 by 32 multiplication. Return the high and low
 * words separately to avoid a second split of a combined integer. */
static __inline__ void sh3_unsigned_product(unsigned a, unsigned b,
                                          unsigned *high, unsigned *low)
{
    unsigned hi, lo;
    __asm__ ("multu %2,%3" : "=h" (hi), "=l" (lo) : "r" (a), "r" (b));
    *high = hi;
    *low = lo;
}
