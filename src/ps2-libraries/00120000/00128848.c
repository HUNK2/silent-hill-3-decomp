/* SH3_RODATA 0x003bd240 */
/* Inferred reduced-range cosine kernel. y carries a small angle correction.
   The image stores the polynomial constants in descending degree order. */
typedef union { double d; struct { unsigned lo; int hi; } w; } Bits;
double __kernel_cos(double x,double y)
{
    int ix;
    double a,hz,z,r,qx;
    do { Bits u; u.d=x; ix=u.w.hi; } while(0);
    ix&=0x7fffffff;
    if(ix<0x3e400000 && (int)x==0) return 1.0;
    z=x*x;
    r=z*(0x1.555555555554cp-5+z*(-0x1.6c16c16c15176p-10+
      z*(0x1.a01a019cb158fp-16+z*(-0x1.27e4f809c52adp-22+
      z*(0x1.1ee9ebdb4b1c4p-29+z*(-0x1.8fae9be8838d4p-37))))));
    if(ix<0x3fd33333) return 1.0-(0.5*z-(z*r-x*y));
    if(ix>0x3fe90000) qx=0.28125;
    else {
        do { Bits u; u.w.hi=ix-0x200000; u.w.lo=0; qx=u.d; } while(0);
    }
    hz=0.5*z-qx;
    a=1.0-qx;
    return a-(hz-(z*r-x*y));
}
