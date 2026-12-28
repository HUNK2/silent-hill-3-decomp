typedef struct { int kind; unsigned sign; int exponent; unsigned fraction; } Decoded;

void candidate(unsigned *p,Decoded *out)
{
    unsigned bits=*p;
    int exponent=(bits>>23)&255;
    unsigned mantissa=bits&0x7fffff;
    out->sign=bits>>31;
    if(!exponent) out->kind=2;
    else {
        out->exponent=exponent-127;
        out->kind=3;
        out->fraction=(mantissa<<7)|0x40000000;
    }
}
