/* Pack the internal representation. The PS2 path flushes underflow to zero. */
typedef unsigned long long Fraction;
typedef struct { int kind, sign, exponent; Fraction fraction; } Parts;
typedef union {
    double value;
    struct {
        Fraction fraction:52;
        Fraction exponent:11;
        Fraction sign:1;
    } bits;
} Packed;

static inline int is_infinite(const Parts *p)
{
    return p->kind == 4;
}

static inline int is_zero(const Parts *p)
{
    return p->kind == 2;
}

double softfloat_pack_double(Parts *p)
{
    Packed result;
    Fraction fraction = p->fraction;
    int exponent = 0;
    unsigned sign = p->sign;
    if ((unsigned)p->kind < 2) {
        exponent = 2047;
        fraction |= 1ULL << 51;
    } else if (is_infinite(p)) {
        exponent = 2047;
        fraction = 0;
    } else if (is_zero(p)) {
        fraction = 0;
    } else if (fraction == 0) {
        exponent = 0;
    } else if (p->exponent < -1022) {
        fraction = 0;
    } else if (p->exponent > 1023) {
        exponent = 2047;
        fraction = 0;
    } else {
        exponent = p->exponent + 1023;
        fraction >>= 8;
    }
    result.bits.fraction = fraction;
    result.bits.exponent = exponent;
    result.bits.sign = sign;
    return result.value;
}

