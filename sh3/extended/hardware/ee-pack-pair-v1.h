/* Interleave the low halves or low words of two integer registers.
 * The first input occupies the less significant part of the result.
 * Only the low 32 or 64 bits respectively are returned. */
static inline unsigned sh3_pack_halves(unsigned low, unsigned high)
{
    unsigned pair;
    asm {
        pextlh pair, high, low
    }
    return pair;
}

static inline unsigned long long sh3_pack_words(unsigned low, unsigned high)
{
    unsigned long long pair;
    asm {
        pextlw pair, high, low
    }
    return pair;
}
