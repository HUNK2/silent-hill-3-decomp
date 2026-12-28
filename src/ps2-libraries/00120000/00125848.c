/* SH3_RODATA 0x003bcab0 */
/* Inferred binary64 power. The constants are the linked EE approximation
   coefficients; exponent reconstruction assumes the original shift semantics. */
typedef union { double d; struct { unsigned lo; int hi; } w; } Bits;
extern const double D_003bc990[],D_003bc9a0[],D_003bc9b0[];
extern const double D_003bca98,D_003bcaa0,D_003bcaa8;
extern double fabs(double),__ieee754_sqrt(double),scalbn(double,int);
double __ieee754_pow(double x,double y)
{
    const double inv=0x1.71547652b82fdp0,invhi=0x1.715475fffffffp0,invlo=0x1.4ae0bf85ddf44p-26;
    const double l1=0x1.3333333333302p-1,l2=0x1.b6db6db6fabffp-2,l3=0x1.55555518f264cp-2,
        l4=0x1.17460a91d4100p-2,l5=0x1.d864a93c9db64p-3,l6=0x1.a7e284a454eefp-3;
    const double cp=0x1.ec709dc3a03fdp-1,cph=0x1.ec709dfffffffp-1,cpl=-0x1.e2fe0145b01f4p-28;
    const double lg=0x1.62e42fefa39efp-1,lghi=0x1.62e4300000000p-1,lglo=-0x1.05c610ca86c38p-29;
    const double p1=0x1.555555555553ep-3,p2=-0x1.6c16c16bebd92p-9,p3=0x1.1566aaf25de2bp-14,
        p4=-0x1.bbd41c5d26bf1p-20,p5=0x1.6376972bea4d0p-25;
    double z,ax,z_h,z_l,p_h,p_l,y1,t1,t2,r,s,t,u,v,w;
    int i,j,k,yisint,n,hx,hy,ix,iy;
    unsigned lx,ly;
    do { Bits b; b.d=x; hx=b.w.hi; lx=b.w.lo; } while(0);
    do { Bits b; b.d=y; hy=b.w.hi; ly=b.w.lo; } while(0);
    ix=hx&0x7fffffff;
    iy=hy&0x7fffffff;
    if((iy|ly)==0) return 1.0;
    if(ix>0x7ff00000 || (ix==0x7ff00000&&lx) ||
       iy>0x7ff00000 || (iy==0x7ff00000&&ly)) return x+y;
    yisint=0;
    if(hx<0) {
        if(iy>=0x43400000) yisint=2;
        else if(iy>=0x3ff00000) {
            k=(iy>>20)-1023;
            if(k>20) {
                j=ly>>(52-k);
                if((j<<(52-k))==ly) yisint=2-(j&1);
            } else if(!ly) {
                j=iy>>(20-k);
                if((j<<(20-k))==iy) yisint=2-(j&1);
            }
        }
    }
    if(ly==0) {
        if(iy==0x7ff00000) {
            if(((ix-0x3ff00000)|lx)==0) return y-y;
            if(ix>=0x3ff00000) return hy>=0?y:0.0;
            return hy<0?-y:0.0;
        }
        if(iy==0x3ff00000) {
            if(hy<0) return 1.0/x;
            return x;
        }
        if(hy==0x40000000) return x*x;
        if(hy==0x3fe00000 && hx>=0) return __ieee754_sqrt(x);
    }
    ax=fabs(x);
    if(!lx && (ix==0x7ff00000||ix==0||ix==0x3ff00000)) {
        z=ax;
        if(hy<0) z=1.0/z;
        if(hx<0) {
            if(((ix-0x3ff00000)|yisint)==0) z=(z-z)/(z-z);
            else if(yisint==1) z=-z;
        }
        return z;
    }
    if(((((unsigned)hx>>31)-1)|yisint)==0) return (x-x)/(x-x);
    if(iy>0x41e00000) {
        if(iy>0x43f00000) {
            if(ix<=0x3fefffff) return hy<0?D_003bca98:0.0;
            if(ix>=0x3ff00000) return hy>0?D_003bca98:0.0;
        }
        if(ix<0x3fefffff) return hy<0?D_003bca98:0.0;
        if(ix>0x3ff00000) return hy>0?D_003bca98:0.0;
        t=x-1.0;
        w=t*t*(0.5-t*(0x1.5555555555555p-2-t*0.25));
        u=invhi*t;
        v=t*invlo-w*inv;
        t1=u+v;
        do { Bits b; b.d=t1; b.w.lo=0; t1=b.d; } while(0);
        t2=v-(t1-u);
    } else {
        double s2,s_h,s_l,t_h,t_l;
        n=0;
        if(ix<0x00100000) {
            ax*=0x1p53;
            n-=53;
            do { Bits b; b.d=ax; ix=b.w.hi; } while(0);
        }
        n+=(ix>>20)-1023;
        j=ix&0xfffff;
        ix=j|0x3ff00000;
        if(j<=0x3988e) k=0;
        else if(j<0xbb67a) k=1;
        else { k=0; n++; ix-=0x100000; }
        do { Bits b; b.d=ax; b.w.hi=ix; ax=b.d; } while(0);
        u=ax-D_003bc990[k];
        v=1.0/(ax+D_003bc990[k]);
        s=u*v;
        s_h=s;
        do { Bits b; b.d=s_h; b.w.lo=0; s_h=b.d; } while(0);
        t_h=0.0;
        do { Bits b; b.d=t_h; b.w.hi=((ix>>1)|0x20000000)+0x80000+(k<<18); t_h=b.d; } while(0);
        t_l=ax-(t_h-D_003bc990[k]);
        s_l=v*((u-s_h*t_h)-s_h*t_l);
        s2=s*s;
        r=s2*s2*(l1+s2*(l2+s2*(l3+s2*(l4+s2*(l5+s2*l6)))));
        r+=s_l*(s_h+s);
        s2=s_h*s_h;
        t_h=3.0+s2+r;
        do { Bits b; b.d=t_h; b.w.lo=0; t_h=b.d; } while(0);
        t_l=r-((t_h-3.0)-s2);
        u=s_h*t_h;
        v=s_l*t_h+t_l*s;
        p_h=u+v;
        do { Bits b; b.d=p_h; b.w.lo=0; p_h=b.d; } while(0);
        p_l=v-(p_h-u);
        z_h=cph*p_h;
        z_l=cpl*p_h+p_l*cp+D_003bc9b0[k];
        t=(double)n;
        t1=((z_h+z_l)+D_003bc9a0[k])+t;
        do { Bits b; b.d=t1; b.w.lo=0; t1=b.d; } while(0);
        t2=z_l-(((t1-t)-D_003bc9a0[k])-z_h);
    }
    s=1.0;
    if(((((unsigned)hx>>31)-1)|(yisint-1))==0) s=-1.0;
    y1=y;
    do { Bits b; b.d=y1; b.w.lo=0; y1=b.d; } while(0);
    p_l=(y-y1)*t1+y*t2;
    p_h=y1*t1;
    z=p_l+p_h;
    do { Bits b; b.d=z; j=b.w.hi; i=b.w.lo; } while(0);
    if(j>=0x40900000) {
        if((j-0x40900000)|i) return s*D_003bcaa0*D_003bcaa0;
        if(p_l+0x1.71547652b82fep-54>z-p_h) return s*D_003bcaa0*D_003bcaa0;
    } else if((j&0x7fffffff)>=0x4090cc00) {
        if((j-0xc090cc00)|i) return s*D_003bcaa8*D_003bcaa8;
        if(p_l<=z-p_h) return s*D_003bcaa8*D_003bcaa8;
    }
    i=j&0x7fffffff;
    k=(i>>20)-1023;
    n=0;
    if(i>0x3fe00000) {
        n=j+(0x100000>>(k+1));
        k=((n&0x7fffffff)>>20)-1023;
        t=0.0;
        do { Bits b; b.d=t; b.w.hi=n&~(0xfffff>>k); t=b.d; } while(0);
        n=((n&0xfffff)|0x100000)>>(20-k);
        if(j<0) n=-n;
        p_h-=t;
    }
    t=p_l+p_h;
    do { Bits b; b.d=t; b.w.lo=0; t=b.d; } while(0);
    u=t*lghi;
    v=(p_l-(t-p_h))*lg+t*lglo;
    z=u+v;
    w=v-(z-u);
    t=z*z;
    t1=z-t*(p1+t*(p2+t*(p3+t*(p4+t*p5))));
    r=(z*t1)/(t1-2.0)-(w+z*w);
    z=1.0-(r-z);
    do { Bits b; b.d=z; j=b.w.hi; } while(0);
    j+=(unsigned)n<<20;
    if((j>>20)<=0) z=scalbn(z,n);
    else { do { Bits b; b.d=z; b.w.hi=j; z=b.d; } while(0); }
    return s*z;
}
