/* Exponent-zero inputs flush to the zero class. Only kind and sign are set in that branch. */
typedef unsigned long long Fraction;
typedef struct { int kind, sign, exponent; Fraction fraction; } Parts;
typedef union {
    double value;
    struct {
        Fraction fraction:52;
        unsigned exponent:11;
        Fraction sign:1;
    } bits;
} Packed;

void softfloat_unpack_double(const double *in, Parts *p)
{
    Packed input;
    Fraction fraction;
    int exponent;
    input.value = *in;
    fraction = input.bits.fraction;
    exponent = input.bits.exponent;
    p->sign = input.bits.sign;
    if (exponent == 0) {
        p->kind = 2;
    } else if (exponent == 2047) {
        p->exponent = 1023;
        if (fraction == 0) {
            p->kind = 4;
            p->fraction = 1ULL << 60;
        } else {
            if (fraction & (1ULL << 51)) p->kind = 1;
            else p->kind = 0;
            p->fraction = fraction;
        }
    } else {
        p->exponent = exponent - 1023;
        p->kind = 3;
        p->fraction = (fraction << 8) | (1ULL << 60);
    }
}
