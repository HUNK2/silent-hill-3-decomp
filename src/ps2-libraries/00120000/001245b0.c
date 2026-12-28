typedef unsigned long long Fraction;
typedef struct { int kind, sign, exponent; Fraction fraction; } Parts;
extern void softfloat_unpack_double(const double *, Parts *);
extern double softfloat_pack_double(Parts *);
extern Parts *softfloat_add_parts(Parts *, Parts *, Parts *);

double softfloat_subtract_double(double x, double y)
{
    Parts left, right, sum;
    softfloat_unpack_double(&x, &left);
    softfloat_unpack_double(&y, &right);
    right.sign ^= 1;
    return softfloat_pack_double(softfloat_add_parts(&left, &right, &sum));
}
