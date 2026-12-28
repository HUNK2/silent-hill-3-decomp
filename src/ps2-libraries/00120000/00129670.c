/* SH3_RODATA 0x003bd318 */
/* Likely a reduced-range sine kernel. Coefficients are from the original
   image, and the helper operations are inferred from the Horner polynomial.
   Assumes a small reduced input with y as an optional low-order correction. */
typedef union { double d; struct { unsigned lo; int hi; } w; } Bits;
double __kernel_sin(double x,double y,int corrected)
{
    double r,v,z;
    int ix;
    do { Bits u; u.d=x; ix=u.w.hi; } while(0);
    ix&=0x7fffffff;
    if(ix<0x3e400000 && (int)x==0) return x;
    z=x*x;
    v=z*x;
    r=0x1.111111110f8a6p-7+z*(-0x1.a01a019c161d5p-13+z*(0x1.71de357b1fe7cp-19+z*(-0x1.ae5e68a2b9ceap-26+z*0x1.5d93a5acfd57bp-33)));
    if(!corrected) return x+v*(-0x1.5555555555549p-3+z*r);
    return x-((z*(0.5*y-v*r)-y)-v*-0x1.5555555555549p-3);
}
