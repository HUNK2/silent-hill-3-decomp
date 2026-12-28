/* Native GNU EE quadword operations. All memory operands are 16-byte
 * aligned. Byte and word subtraction wrap within each lane. */
typedef unsigned int sh3_mmi_block __attribute__((mode(TI),aligned(16)));

static __inline__ sh3_mmi_block sh3_mmi_load(const void *p)
{
    return *(const sh3_mmi_block *)p;
}

static __inline__ void sh3_mmi_store(void *p, sh3_mmi_block x)
{
    *(sh3_mmi_block *)p = x;
}

static __inline__ sh3_mmi_block sh3_mmi_repeat(unsigned long long x)
{
    sh3_mmi_block result;
    __asm__ ("pcpyld %0,%1,%1" : "=r" (result) : "r" (x));
    return result;
}

static __inline__ sh3_mmi_block sh3_mmi_xor(sh3_mmi_block a, sh3_mmi_block b)
{
    sh3_mmi_block result;
    __asm__ ("pxor %0,%1,%2" : "=r" (result) : "r" (a), "r" (b));
    return result;
}

static __inline__ sh3_mmi_block sh3_mmi_not(sh3_mmi_block x)
{
    sh3_mmi_block result;
    __asm__ ("pnor %0,$0,%1" : "=r" (result) : "r" (x));
    return result;
}

static __inline__ sh3_mmi_block sh3_mmi_and(sh3_mmi_block a, sh3_mmi_block b)
{
    sh3_mmi_block result;
    __asm__ ("pand %0,%1,%2" : "=r" (result) : "r" (a), "r" (b));
    return result;
}

static __inline__ sh3_mmi_block sh3_mmi_subb(sh3_mmi_block a, sh3_mmi_block b)
{
    sh3_mmi_block result;
    __asm__ ("psubb %0,%1,%2" : "=r" (result) : "r" (a), "r" (b));
    return result;
}

static __inline__ sh3_mmi_block sh3_mmi_subw(sh3_mmi_block a, sh3_mmi_block b)
{
    sh3_mmi_block result;
    __asm__ ("psubw %0,%1,%2" : "=r" (result) : "r" (a), "r" (b));
    return result;
}

/* Fold a pair of 64-bit masks. The low half of PCPYUD carries the
 * selected upper half. The scalar OR consumes only the low halves. */
static __inline__ unsigned long long sh3_mmi_fold(sh3_mmi_block x)
{
    unsigned long long high, result;
    __asm__ ("pcpyud %0,%1,%1" : "=r" (high) : "r" (x));
    __asm__ ("or %0,%1,%2" : "=r" (result) : "r" (high), "r" (x));
    return result;
}
