/* Broadcast the low halfword to all four lanes of the low doubleword.
 * The upper 64 bits of PCPYH are deliberately outside this interface. */
static __inline__ unsigned long long sh3_gfill_half(unsigned long long value)
{
    unsigned long long pattern;
    __asm__ ("pcpyh %0,%1" : "=r" (pattern) : "r" (value));
    return pattern;
}

/* Fill one aligned quadword with two copies of a 64-bit pattern. */
typedef unsigned int sh3_fill_word __attribute__((mode(TI),aligned(16)));
static __inline__ void sh3_gfill_store(void *p, unsigned long long pattern)
{
    sh3_fill_word block;
    __asm__ ("pcpyld %0,%1,%1" : "=r" (block) : "r" (pattern));
    *(sh3_fill_word *)p = block;
}
