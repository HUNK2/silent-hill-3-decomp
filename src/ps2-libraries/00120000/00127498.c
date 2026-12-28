/* Single-precision inverse sine, inferred from the sign and argument
   reduction paths. Coefficients match the observed instruction literals. */
typedef union { float f; int i; } Bits;
extern float fabsf(float), __ieee754_sqrtf(float);
float __ieee754_asinf(float x)
{
    const float high=0x1.921fb4p0f,low=0x1.4442d0p-24f,quarter=0x1.921fb4p-1f;
    const float p0=0x1.555554p-3f,p1=-0x1.4d611ep-2f,p2=0x1.9c1550p-3f,
                p3=-0x1.48228cp-5f,p4=0x1.9efe08p-11f,p5=0x1.23de10p-15f,
                q1=-0x1.33a270p1f,q2=0x1.02ae58p1f,q3=-0x1.6066c0p-1f,q4=0x1.3b8c5ap-4f;
    float t,w,p,q,c,r,s;
    int hx,ix;
    do { Bits u; u.f=x; hx=u.i; } while(0);
    ix=hx&0x7fffffff;
    if(ix==0x3f800000) return x*high+x*low;
    if(ix>0x3f800000) return (x-x)/(x-x);
    if(ix<0x3f000000) {
        if(ix<0x32000000) {
            if(x+0x1.93e592p99f>1.0f) return x;
        } else {
            t=x*x;
            p=t*(p0+t*(p1+t*(p2+t*(p3+t*(p4+t*p5)))));
            q=1.0f+t*(q1+t*(q2+t*(q3+t*q4)));
            w=p/q;
            return x+x*w;
        }
    }
    w=1.0f-fabsf(x);
    t=w*0.5f;
    p=t*(p0+t*(p1+t*(p2+t*(p3+t*(p4+t*p5)))));
    q=1.0f+t*(q1+t*(q2+t*(q3+t*q4)));
    s=__ieee754_sqrtf(t);
    if(ix>=0x3f79999a) {
        w=p/q;
        t=high-(2.0f*(s+s*w)-low);
    } else {
        int bits;
        w=s;
        do { Bits u; u.f=w; bits=u.i; } while(0);
        do { Bits u; u.i=bits&0xfffff000; w=u.f; } while(0);
        c=(t-w*w)/(s+w);
        r=p/q;
        p=2.0f*s*r-(low-2.0f*c);
        q=quarter-2.0f*w;
        t=quarter-(p-q);
    }
    if(hx>0) return t;
    return -t;
}
