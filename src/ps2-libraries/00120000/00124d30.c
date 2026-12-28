/* Software floating point support, following the usual fp-bit layout. */
typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} FloatClass;

typedef struct {
    FloatClass class;
    unsigned sign;
    int exponent;
    union {
        unsigned long long ll;
        unsigned words[2];
    } fraction;
} Unpacked;

typedef union {
    double value;
    unsigned long long raw;
} DoubleBits;

static inline int is_nan(const Unpacked *x)
{
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

static inline int is_infinite(const Unpacked *x)
{
    return x->class == CLASS_INFINITY;
}

static inline int is_zero(const Unpacked *x)
{
    return x->class == CLASS_ZERO;
}

extern void softfloat_unpack_double(const DoubleBits *, Unpacked *);

/* Convert a double to an unsigned 32-bit integer, with saturation. */
unsigned softfloat_double_to_uint(double value)
{
    Unpacked a;
    DoubleBits bits;

    bits.value = value;
    softfloat_unpack_double(&bits, &a);
    if (is_zero(&a))
        return 0;
    if (is_nan(&a))
        return 0;
    if (a.sign)
        return 0;
    if (is_infinite(&a))
        return 0xffffffff;
    if (a.exponent < 0)
        return 0;
    if (a.exponent > 31)
        return 0xffffffff;
    else if (a.exponent > 60)
        return a.fraction.ll << (a.exponent - 60);
    else
        return a.fraction.ll >> (60 - a.exponent);
}
