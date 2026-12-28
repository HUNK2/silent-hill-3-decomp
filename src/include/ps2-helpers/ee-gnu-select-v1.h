/* Keep a signed result unless the flag is nonzero. */
static __inline__ int sh3_clear_if(int value, int flag)
{
    __asm__ ("movn %0,$0,%1" : "+r" (value) : "r" (flag));
    return value;
}
