/* libgcc __muldi3: 64-bit multiply from 32-bit halves (little endian). */
typedef union {
    long long ll;
    struct { int low, high; } s;
} DIunion;

static inline long long umulsidi3(unsigned u, unsigned v)
{
    DIunion w;
    unsigned high, low;

    sh3_unsigned_product(u, v, &high, &low);
    w.s.low = low;
    w.s.high = high;
    return w.ll;
}

long long multiply_int64(long long u, long long v)
{
    DIunion w;
    DIunion uu, vv;

    uu.ll = u;
    vv.ll = v;
    w.ll = umulsidi3(uu.s.low, vv.s.low);
    w.s.high += (unsigned)uu.s.low * (unsigned)vv.s.high
        + (unsigned)uu.s.high * (unsigned)vv.s.low;
    return w.ll;
}
