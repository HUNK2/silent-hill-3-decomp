/* Inferred unpacked double format. The low-word shift is conditional
   on a lost low bit in the target's overflow path. */
typedef unsigned long long Fraction;
typedef struct { int kind, sign, exponent; Fraction fraction; } Parts;
extern Parts D_003bc810;
extern void softfloat_unpack_double(const double *,Parts *);
extern double softfloat_pack_double(Parts *);
static inline int is_nan(const Parts *p) { return (unsigned)p->kind < 2; }
static inline int is_infinite(const Parts *p) { return p->kind == 4; }
static inline int is_zero(const Parts *p) { return p->kind == 2; }
static inline Parts *normalize(Fraction low, Fraction high, Parts *a, Parts *b, Parts *out)
{
    out->exponent = a->exponent + b->exponent + 4;
    out->sign = a->sign != b->sign;
    while(high>=(1ULL<<61)) {
        int bit=high&1;
        high>>=1;
        out->exponent++;
        if (bit) {
            low >>= 1;
            low |= 1ULL << 63;
        }
    }
    while(high<(1ULL<<60)) {
        high<<=1;
        if(low&(1ULL<<63)) high|=1;
        low<<=1;
        out->exponent--;
    }
    out->fraction=high;
    out->kind=3;
    return out;
}
static inline Parts *multiply(Parts *a,Parts *b,Parts *out)
{
    Fraction low;
    Fraction al,ah,bl,bh,ll,lh,hl,hh,carry,high;
    if(is_nan(a)) { a->sign=a->sign!=b->sign; return a; }
    if(is_nan(b)) { b->sign=a->sign!=b->sign; return b; }
    if(is_infinite(a)) {
        if(is_zero(b)) return &D_003bc810;
        a->sign=a->sign!=b->sign;
        return a;
    }
    if(is_infinite(b)) {
        if(is_zero(a)) return &D_003bc810;
        b->sign=a->sign!=b->sign;
        return b;
    }
    if(is_zero(a)) {
        a->sign=a->sign!=b->sign;
        return a;
    }
    if(is_zero(b)) {
        b->sign=a->sign!=b->sign;
        return b;
    }
    al=a->fraction&0xffffffffULL;
    ah=a->fraction>>32;
    bl=b->fraction&0xffffffffULL;
    bh=b->fraction>>32;
    ll=bl*al;
    lh=bh*al;
    hl=bl*ah;
    hh=bh*ah;
    {
        Fraction middle=lh+hl;
        carry=0;
        if(middle<lh) carry=1ULL<<32;
        low = ll;
        low += middle << 32;
        if(low<ll) carry++;
        high=carry+(((middle>>32)&0xffffffffULL)+hh);
    }
    return normalize(low, high, a, b, out);
}
double softfloat_multiply_double(double x,double y)
{
    Parts a,b,out;
    softfloat_unpack_double(&x,&a);
    softfloat_unpack_double(&y,&b);
    return softfloat_pack_double(multiply(&a,&b,&out));
}





