/* Interleave both halfword lanes of each input, preserving all 64 bits.
 * In order from low to high the result is a.lo, b.lo, a.hi, b.hi. */
static inline unsigned long long sh3_interleave16(unsigned a, unsigned b)
{
    unsigned long long combined;
    asm {
        pextlh combined, b, a
    }
    return combined;
}
