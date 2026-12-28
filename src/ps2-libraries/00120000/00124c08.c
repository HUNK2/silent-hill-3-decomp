typedef unsigned long long Fraction;
typedef struct { int kind, sign, exponent; Fraction fraction; } Parts;
extern void softfloat_unpack_double(const double *, Parts *);
static inline int is_zero(const Parts *p) { return p->kind == 2; }
static inline int is_nan(const Parts *p) { return (unsigned)p->kind < 2; }
static inline int is_infinite(const Parts *p) { return p->kind == 4; }

int softfloat_double_to_int(double x)
{
    Parts p;
    int value;
    softfloat_unpack_double(&x, &p);
    if (is_zero(&p)) return 0;
    if (is_nan(&p)) return 0;
    if (is_infinite(&p)) return p.sign ? (-2147483647 - 1) : 2147483647;
    if (p.exponent < 0) return 0;
    if (p.exponent >= 31) return p.sign ? (-2147483647 - 1) : 2147483647;
    value = p.fraction >> (60 - p.exponent);
    return p.sign ? -value : value;
}
