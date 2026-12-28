/* Float classification fields are inferred from the unpacking helper. */
typedef struct { int kind, sign, exponent; unsigned int fraction; } Parts;
extern void softfloat_unpack_float(const float *, Parts *);
extern double __make_dp(int, int, int, unsigned long long);
double float_to_double(float x)
{
    Parts p;
    softfloat_unpack_float(&x, &p);
    return __make_dp(p.kind, p.sign, p.exponent, (unsigned long long)p.fraction << 30);
}
