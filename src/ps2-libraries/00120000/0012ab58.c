/* Inferred arctangent. The upper and lower correction tables and the
   two interleaved coefficient sequences are observed image references. */
typedef union { double d; struct { unsigned lo; int hi; } w; } Bits;
extern const double D_003bd478[],D_003bd498[],D_003bd4b8[],D_003bd520;
extern double fabs(double);
double atan(double x)
{
    double w,s1,s2,z;
    int ix,hx,id;
    do { Bits u; u.d=x; hx=u.w.hi; } while(0);
    ix=hx&0x7fffffff;
    if(ix>=0x44100000) {
        unsigned low;
        do { Bits u; u.d=x; low=u.w.lo; } while(0);
        if(ix>0x7ff00000 || (ix==0x7ff00000 && low!=0)) return x+x;
        if(hx>0) return D_003bd478[3]+D_003bd498[3];
        return -D_003bd478[3]-D_003bd498[3];
    }
    if(ix<0x3fdc0000) {
        if(ix<0x3e200000 && x+D_003bd520>1.0) return x;
        id=-1;
    } else {
        x=fabs(x);
        if(ix<0x3ff30000) {
            if(ix<0x3fe60000) {
                id=0;
                x=(2.0*x-1.0)/(2.0+x);
            } else {
                id=1;
                x=(x-1.0)/(x+1.0);
            }
        } else if(ix<0x40038000) {
            id=2;
            x=(x-1.5)/(1.0+1.5*x);
        } else {
            id=3;
            x=-1.0/x;
        }
    }
    z=x*x;
    w=z*z;
    s1=z*(D_003bd4b8[0]+w*(D_003bd4b8[2]+w*(D_003bd4b8[4]+
       w*(D_003bd4b8[6]+w*(D_003bd4b8[8]+w*D_003bd4b8[10])))));
    s2=w*(D_003bd4b8[1]+w*(D_003bd4b8[3]+w*(D_003bd4b8[5]+
       w*(D_003bd4b8[7]+w*D_003bd4b8[9]))));
    if(id<0) return x-x*(s1+s2);
    z=D_003bd478[id]-((x*(s1+s2)-D_003bd498[id])-x);
    return hx<0?-z:z;
}
