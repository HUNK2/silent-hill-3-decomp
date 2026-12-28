/* Packed integer primitives use all 128 bits of an EE general register.
 * Max compares four signed words. Bit operations have no lane boundaries. */
static inline __int128 sh3_packed_max(__int128 a, __int128 b)
{
    __int128 result;
    asm {
        pmaxw result, a, b
    }
    return result;
}

static inline unsigned __int128 sh3_packed_not(unsigned __int128 value)
{
    unsigned __int128 result;
    asm {
        pnor result, zero, value
    }
    return result;
}

static inline unsigned __int128 sh3_packed_and(unsigned __int128 a, unsigned __int128 b)
{
    unsigned __int128 result;
    asm {
        pand result, a, b
    }
    return result;
}

static inline unsigned __int128 sh3_packed_or(unsigned __int128 a, unsigned __int128 b)
{
    unsigned __int128 result;
    asm {
        por result, a, b
    }
    return result;
}
