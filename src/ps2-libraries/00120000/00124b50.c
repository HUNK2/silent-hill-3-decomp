/* Zero class and sign are sufficient for the packer. It ignores uninitialized exponent and fraction fields for zero. */
typedef unsigned long long Fraction;
typedef struct { int kind, sign, exponent; Fraction fraction; } Parts;
extern double softfloat_pack_double(Parts *);

double softfloat_int_to_double(int x)
{
    Parts p;
    p.kind = 3;
    p.sign = x < 0;
    if (x == 0) {
        p.kind = 2;
    } else {
        p.exponent = 60;
        if (p.sign) {
            if (x == (-2147483647 - 1)) return -2147483648.0;
            p.fraction = -x;
        } else p.fraction = x;
        while (p.fraction < (1ULL << 60)) {
            p.fraction <<= 1;
            p.exponent--;
        }
    }
    return softfloat_pack_double(&p);
}
