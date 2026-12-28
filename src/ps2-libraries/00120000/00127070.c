/* Single precision inverse cosine, inferred from range split and polynomial.
 * Coefficients rounded to the EE values loaded in the three branches. */
typedef union { float f; int i; } Bits;
extern float __ieee754_sqrtf(float);
float __ieee754_acosf(float x)
{
    const float one=1.0f,pi=0x1.921fb4p1f,
    halfpi_hi=0x1.921fb4p0f,halfpi_lo=0x1.4442d0p-24f,
    p0=0x1.555554p-3f,p1=-0x1.4d611ep-2f,p2=0x1.9c1550p-3f,
    p3=-0x1.48228cp-5f,p4=0x1.9efe08p-11f,p5=0x1.23de10p-15f,
    q1=-0x1.33a270p1f,q2=0x1.02ae58p1f,q3=-0x1.6066c0p-1f,
    q4=0x1.3b8c5ap-4f;
    float z,p,q,r,w,s,c,df;
    int hx,ix;
    do { Bits u; u.f=x; hx=u.i; } while(0);
    ix=hx&0x7fffffff;
    if(ix==0x3f800000){
        if(hx>0)return 0.0f;
        return pi;
    }else if(ix>0x3f800000) return (x-x)/(x-x);
    if(ix<0x3f000000){
        if(ix<=0x23000000)return halfpi_hi;
        z=x*x;
        p=z*(p0+z*(p1+z*(p2+z*(p3+z*(p4+z*p5)))));
        q=one+z*(q1+z*(q2+z*(q3+z*q4)));
        r=p/q;
        return halfpi_hi-(x-(halfpi_lo-x*r));
    }else if(hx<0){
        z=(one+x)*0.5f;
        p=z*(p0+z*(p1+z*(p2+z*(p3+z*(p4+z*p5)))));
        q=one+z*(q1+z*(q2+z*(q3+z*q4)));
        s=__ieee754_sqrtf(z);
        r=p/q;
        w=r*s-halfpi_lo;
        return pi-2.0f*(s+w);
    }else{
        z=(one-x)*0.5f;
        s=__ieee754_sqrtf(z);
        df=s;
        {
            int idf;
            do { Bits u; u.f=df; idf=u.i; } while(0);
            do { Bits u; u.i=idf&0xfffff000; df=u.f; } while(0);
        }
        c=(z-df*df)/(s+df);
        p=z*(p0+z*(p1+z*(p2+z*(p3+z*(p4+z*p5)))));
        q=one+z*(q1+z*(q2+z*(q3+z*q4)));
        r=p/q;
        w=r*s+c;
        return 2.0f*(df+w);
    }
}
