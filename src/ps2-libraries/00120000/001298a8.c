/* SH3_RODATA 0x003bd3d0 */
/* Inferred binary64 tangent kernel, including compensated reciprocal. */
typedef union { double d; struct { unsigned lo; int hi; } w; } Bits;
extern const double D_003bd368[];
extern double fabs(double);
double __kernel_tan(double x,double y,int mode)
{
    double z,r,v,w,s;
    int ix,hx;
    do { Bits u; u.d=x; hx=u.w.hi; } while(0);
    ix=hx&0x7fffffff;
    if(ix<0x3e300000 && (int)x==0) {
        unsigned lo;
        do { Bits u; u.d=x; lo=u.w.lo; } while(0);
        if((ix|lo|(mode+1))==0) return 1.0/fabs(x);
        return mode==1?x:-1.0/x;
    }
    if(ix>=0x3fe59428) {
        if(hx<0) { x=-x; y=-y; }
        z=0x1.921fb54442d17p-1-x;
        w=0x1.1a62633145c06p-55-y;
        x=z+w;
        y=0;
    }
    z=x*x;
    w=z*z;
    r=D_003bd368[1]+w*(D_003bd368[3]+w*(D_003bd368[5]+
      w*(D_003bd368[7]+w*(D_003bd368[9]+w*D_003bd368[11]))));
    v=z*(D_003bd368[2]+w*(D_003bd368[4]+w*(D_003bd368[6]+
      w*(D_003bd368[8]+w*(D_003bd368[10]+w*D_003bd368[12])))));
    s=z*x;
    r=y+z*(s*(r+v)+y);
    r+=D_003bd368[0]*s;
    w=x+r;
    if(ix>=0x3fe59428) {
        v=(double)mode;
        return (double)(1-((hx>>30)&2))*(v-2.0*(x-(w*w/(w+v)-r)));
    }
    if(mode==1) return w;
    else {
        double a,b;
        z=w;
        do { Bits u; u.d=z; u.w.lo=0; z=u.d; } while(0);
        v=r-(z-x);
        b=a=-1.0/w;
        do { Bits u; u.d=b; u.w.lo=0; b=u.d; } while(0);
        s=1.0+b*z;
        return b+a*(s+b*v);
    }
}
