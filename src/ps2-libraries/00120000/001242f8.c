/* Inferred unpacked double format, with sticky low bit during alignment. */
typedef unsigned long long Fraction;
typedef struct { int kind, sign, exponent; Fraction fraction; } Parts;
extern Parts D_003bc810;
static inline int is_nan(const Parts *p) { return (unsigned)p->kind < 2; }
static inline int is_infinite(const Parts *p) { return p->kind == 4; }
static inline int is_zero(const Parts *p) { return p->kind == 2; }
Parts *softfloat_add_parts(Parts *a,Parts *b,Parts *out)
{
    int ea,eb,gap;
    Fraction fa,fb;
    if(is_nan(a)) return a;
    if(is_nan(b)) return b;
    if(is_infinite(a)) {
        if(is_infinite(b) && a->sign!=b->sign) return &D_003bc810;
        return a;
    }
    if(is_infinite(b)) return b;
    if(is_zero(b)) {
        if(is_zero(a)) {
            *out=*a;
            out->sign=a->sign&b->sign;
            return out;
        }
        return a;
    }
    if(is_zero(a)) return b;
    ea=a->exponent;
    eb=b->exponent;
    fa=a->fraction;
    fb=b->fraction;
    gap=ea-eb;
    if(gap<0) gap=-gap;
    if(gap<64) {
        while(eb<ea) {
            eb++;
            fb=(fb&1)|(fb>>1);
        }
        while(ea<eb) {
            ea++;
            fa=(fa&1)|(fa>>1);
        }
    } else if(ea>eb) {
        fb=0;
    } else {
        ea=eb;
        fa=0;
    }
    if(a->sign!=b->sign) {
        long long diff=a->sign?fb-fa:fa-fb;
        if(diff>=0) {
            out->exponent=ea;
            out->fraction=diff;
            out->sign=0;
        } else {
            out->sign=1;
            out->exponent=ea;
            out->fraction=-diff;
        }
        while(out->fraction && out->fraction<(1ULL<<60)) {
            out->exponent--;
            out->fraction<<=1;
        }
    } else {
        out->sign=a->sign;
        out->exponent=ea;
        out->fraction=fa+fb;
    }
    out->kind=3;
    if(out->fraction>=(1ULL<<61)) {
        out->fraction=(out->fraction&1)|(out->fraction>>1);
        out->exponent++;
    }
    return out;
}
