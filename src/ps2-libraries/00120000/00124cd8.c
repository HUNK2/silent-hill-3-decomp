/* On the PS2 compiler ABI, unpacked zero records carry only class and sign. The final packer ignores both the exponent and fraction arguments in that class. */
typedef unsigned long long Fraction;
typedef struct { int kind, sign, exponent; Fraction fraction; } Parts;
extern void softfloat_unpack_double(const double *, Parts *);
extern float softfloat_make_float(int, int, int, unsigned);

float double_to_float(double x)
{
    Parts p;
    unsigned frac;
    softfloat_unpack_double(&x, &p);
    frac = p.fraction >> 30;
    if (p.fraction & 0x3fffffffULL) frac |= 1;
    return softfloat_make_float(p.kind, p.sign, p.exponent, frac);
}
