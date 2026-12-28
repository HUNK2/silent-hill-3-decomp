/* SH3_RODATA 0x003bc8a8 */
/* Inferred inverse sine, EE software double arithmetic. */
typedef union { double d; struct { unsigned lo;int hi; } w; } Double;
extern const double D_003bc8a0;
extern double __ieee754_sqrt(double),fabs(double);
double __ieee754_asin(double x)
{
    const double high=0x1.921fb54442d18p0,low=0x1.1a62633145c07p-54,quarter=0x1.921fb54442d17p-1;
    const double p0=0x1.5555555555555p-3,p1=-0x1.4d61203eb6f7cp-2,p2=0x1.9c1550e884454p-3,
        p3=-0x1.48228b5688f3bp-5,p4=0x1.9efe07501b288p-11,p5=0x1.23de10dfdf709p-15,
        q1=-0x1.33a271c8a2d4ap1,q2=0x1.02ae59c598ac7p1,q3=-0x1.6066c1b8d0158p-1,q4=0x1.3b8c5b12e9281p-4;
    double t,w,p,q,c,r,s;
    int hx,ix;
    do {Double u;u.d=x;hx=u.w.hi;} while(0);
    ix=hx&0x7fffffff;
    if(ix>=0x3ff00000){
        unsigned lo;
        do {Double u;u.d=x;lo=u.w.lo;} while(0);
        if(((ix-0x3ff00000)|lo)==0)return x*high+x*low;
        return (x-x)/(x-x);
    }else if(ix<0x3fe00000){
        if(ix<0x3e400000){
            if(x+D_003bc8a0>1.0)return x;
        }else{
            t=x*x;
            p=t*(p0+t*(p1+t*(p2+t*(p3+t*(p4+t*p5)))));
            q=1.0+t*(q1+t*(q2+t*(q3+t*q4)));
            w=p/q;
            return x+x*w;
        }
    }
    w=1.0-fabs(x);
    t=w*0.5;
    p=t*(p0+t*(p1+t*(p2+t*(p3+t*(p4+t*p5)))));
    q=1.0+t*(q1+t*(q2+t*(q3+t*q4)));
    s=__ieee754_sqrt(t);
    if(ix>=0x3fef3333){
        w=p/q;
        t=high-(2.0*(s+s*w)-low);
    }else{
        w=s;
        do {Double u;u.d=w;u.w.lo=0;w=u.d;} while(0);
        c=(t-w*w)/(s+w);
        r=p/q;
        p=2.0*s*r-(low-2.0*c);
        q=quarter-2.0*w;
        t=quarter-(p-q);
    }
    if(hx>0)return t;
    return -t;
}
