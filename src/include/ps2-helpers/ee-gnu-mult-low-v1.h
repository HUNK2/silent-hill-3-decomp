/* Signed word product. Keep the low word of HI:LO as a bit pattern.
 * The compiler handles reading LO and knows that HI is clobbered. */
static __inline__ unsigned sh3_gmult_low(int a, int b)
{
    unsigned product;
    __asm__ ("mult %1,%2" : "=l" (product) : "r" (a), "r" (b) : "hi");
    return product;
}
