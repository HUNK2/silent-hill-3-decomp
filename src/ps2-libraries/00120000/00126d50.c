/* Inferred binary64 square root. The high and low words follow the
   little-endian EE layout. Exponent shifts assume the EE integer model. */
typedef union { double d; struct { unsigned lo; int hi; } w; } Bits;
double __ieee754_sqrt(double x)
{
    const double one=1.0,tiny=1e-300;
    double z;
    int sign=0x80000000;
    unsigned r,t1,s1,ix1,q1;
    int ix0,s0,q,m,t,i;
    do { Bits u; u.d=x; ix0=u.w.hi; ix1=u.w.lo; } while(0);
    if((ix0&0x7ff00000)==0x7ff00000) return x*x+x;
    if(ix0<=0) {
        if(((ix0&~sign)|ix1)==0) return x;
        if(ix0<0) return (x-x)/(x-x);
    }
    m=ix0>>20;
    if(m==0) {
        while(ix0==0) {
            m-=21;
            ix0|=ix1>>11;
            ix1<<=21;
        }
        for(i=0;(ix0&0x100000)==0;i++) ix0<<=1;
        m-=i-1;
        ix0|=ix1>>(32-i);
        ix1<<=i;
    }
    m-=1023;
    ix0=(ix0&0xfffff)|0x100000;
    if(m&1) {
        ix0+=ix0+((ix1&sign)>>31);
        ix1+=ix1;
    }
    m>>=1;
    ix0+=ix0+((ix1&sign)>>31);
    ix1+=ix1;
    q=q1=s0=s1=0;
    r=0x200000;
    while(r) {
        t=s0+r;
        if(t<=ix0) {
            s0=t+r;
            ix0-=t;
            q+=r;
        }
        ix0+=ix0+((ix1&sign)>>31);
        ix1+=ix1;
        r>>=1;
    }
    r=sign;
    while(r) {
        t1=s1+r;
        t=s0;
        if(t<ix0||(t==ix0&&t1<=ix1)) {
            s1=t1+r;
            if((t1&sign)==sign&&(s1&sign)==0) s0++;
            ix0-=t;
            if(ix1<t1) ix0--;
            ix1-=t1;
            q1+=r;
        }
        ix0+=ix0+((ix1&sign)>>31);
        ix1+=ix1;
        r>>=1;
    }
    if(ix0|ix1) {
        z=one-tiny;
        if(z>=one) {
            z=one+tiny;
            if(q1==0xffffffff) { q1=0; q++; }
            else if(z>one) {
                if(q1==0xfffffffe) q++;
                q1+=2;
            } else q1+=q1&1;
        }
    }
    ix0=(q>>1)+0x3fe00000;
    ix1=q1>>1;
    if(q&1) ix1|=sign;
    ix0+=(unsigned)m<<20;
    do { Bits u; u.w.hi=ix0; u.w.lo=ix1; z=u.d; } while(0);
    return z;
}
