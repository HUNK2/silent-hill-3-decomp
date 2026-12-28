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

static inline int is_nan(Unpacked *x)
{
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

static inline int is_infinite(Unpacked *x)
{
    return x->class == CLASS_INFINITY;
}

static inline int is_zero(Unpacked *x)
{
    return x->class == CLASS_ZERO;
}

extern Unpacked D_003bc810; /* Canonical quiet NaN. */
extern void softfloat_unpack_double(DoubleBits *, Unpacked *);
extern double softfloat_pack_double(Unpacked *);

static inline Unpacked *quiet_nan(void)
{
    return &D_003bc810;
}

static inline Unpacked *divide_parts(Unpacked *a, Unpacked *b)
{
    unsigned long long bit, numerator, denominator, quotient;

    if (is_nan(a))
        return a;
    if (is_nan(b))
        return b;
    a->sign = a->sign ^ b->sign;
    if (is_infinite(a) || is_zero(a)) {
        if (a->class == b->class)
            return quiet_nan();
        return a;
    }
    if (is_infinite(b)) {
        a->fraction.ll = 0;
        a->exponent = 0;
        return a;
    }
    if (is_zero(b)) {
        a->class = CLASS_INFINITY;
        return a;
    }
    a->exponent = a->exponent - b->exponent;
    numerator = a->fraction.ll;
    denominator = b->fraction.ll;
    if (numerator < denominator) {
        numerator *= 2;
        a->exponent--;
    }
    bit = 1ULL << 60;
    quotient = 0;
    while (bit) {
        if (numerator >= denominator) {
            quotient |= bit;
            numerator -= denominator;
        }
        bit >>= 1;
        numerator *= 2;
    }
    a->fraction.ll = quotient;
    return a;
}

/* Software division of two doubles. */
double softfloat_divide_double(double left, double right)
{
    Unpacked a, b, *result;
    DoubleBits left_bits, right_bits;

    left_bits.value = left;
    right_bits.value = right;
    softfloat_unpack_double(&left_bits, &a);
    softfloat_unpack_double(&right_bits, &b);
    result = divide_parts(&a, &b);
    return softfloat_pack_double(result);
}
