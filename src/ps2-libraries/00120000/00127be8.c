/* Inferred single-precision power. The range tests and denormal
   treatment here track the EE path, not general IEEE libm behavior. */
typedef union { float f; int i; } Bits;
extern const float D_003bcdc0[],D_003bcdc8[],D_003bcdd0[],D_003bce44;
extern float fabsf(float),__ieee754_sqrtf(float),scalbnf(float,int);
float __ieee754_powf(float x,float y)
{
    const float one=1.0f,two=2.0f,huge=0x1.93e592p99f,tiny=0x1.4484bep-100f;
    const float inv=0x1.715474p0f,invhi=0x1.715400p0f,invlo=0x1.d94adep-18f;
    const float l1=0x1.333332p-1f,l2=0x1.b6db6ep-2f,l3=0x1.555556p-2f,
        l4=0x1.174608p-2f,l5=0x1.d864a8p-3f,l6=0x1.a7e284p-3f;
    const float cp=0x1.ec709cp-1f,cph=0x1.ec7000p-1f,cpl=0x1.3b873ep-18f;
    const float log2=0x1.62e42ep-1f,loghi=0x1.62e400p-1f,loglo=0x1.7f7d18p-20f;
    const float p1=0x1.555554p-3f,p2=-0x1.6c16c0p-9f,p3=0x1.1566a8p-14f,
        p4=-0x1.bbd41cp-20f,p5=0x1.637696p-25f;
    float z,ax,z_h,z_l,p_h,p_l,y1,t1,t2,r,s,t,u,v,w;
    int i,j,k,yisint,n,hx,hy,ix,iy;
    do { Bits b; b.f=x; hx=b.i; } while(0);
    do { Bits b; b.f=y; hy=b.i; } while(0);
    ix=hx&0x7fffffff;
    iy=hy&0x7fffffff;
    if(iy<0x00800000) return one;
    yisint=0;
    if(hx<0) {
        if(iy>=0x4b800000) yisint=2;
        else if(iy>=0x3f800000) {
            k=(iy>>23)-127;
            j=iy>>(23-k);
            if((j<<(23-k))==iy) yisint=2-(j&1);
        }
    }
    if(iy==0x3f800000) {
        if(hy<0) return one/x;
        return x;
    }
    if(hy==0x40000000) return x*x;
    if(hy==0x3f000000 && hx>=0) return __ieee754_sqrtf(x);
    ax=fabsf(x);
    if(ix<0x00800000 || ix==0x3f800000) {
        z=ax;
        if(hy<0) z=one/z;
        if(hx<0) {
            if(((ix-0x3f800000)|yisint)==0) z=(z-z)/(z-z);
            else if(yisint==1) z=-z;
        }
        return z;
    }
    if(((((unsigned)hx>>31)-1)|yisint)==0) return (x-x)/(x-x);
    if(iy>0x4d000000) {
        if(ix<0x3f7ffff8) return hy<0?D_003bce44:0.0f;
        if(ix>0x3f800007) return hy>0?D_003bce44:0.0f;
        t=x-one;
        w=t*t*(0.5f-t*(0x1.555554p-2f-t*0.25f));
        u=invhi*t;
        v=t*invlo-w*inv;
        t1=u+v;
        do { Bits b; b.f=t1; i=b.i; } while(0);
        do { Bits b; b.i=i&~4095; t1=b.f; } while(0);
        t2=v-(t1-u);
    } else {
        float s2,s_h,s_l,t_h,t_l;
        n=0;
        n+=(ix>>23)-127;
        j=ix&0x007fffff;
        ix=j|0x3f800000;
        if(j<=0x1cc471) k=0;
        else if(j<0x5db3d7) k=1;
        else { k=0; n++; ix-=0x00800000; }
        do { Bits b; b.i=ix; ax=b.f; } while(0);
        u=ax-D_003bcdc0[k];
        v=one/(ax+D_003bcdc0[k]);
        s=u*v;
        s_h=s;
        do { Bits b; b.f=s_h; i=b.i; } while(0);
        do { Bits b; b.i=i&~4095; s_h=b.f; } while(0);
        do { Bits b; b.i=((ix>>1)|0x20000000)+0x40000+(k<<21); t_h=b.f; } while(0);
        t_l=ax-(t_h-D_003bcdc0[k]);
        s_l=v*((u-s_h*t_h)-s_h*t_l);
        s2=s*s;
        r=s2*s2*(l1+s2*(l2+s2*(l3+s2*(l4+s2*(l5+s2*l6)))));
        r+=s_l*(s_h+s);
        s2=s_h*s_h;
        t_h=3.0f+s2+r;
        do { Bits b; b.f=t_h; i=b.i; } while(0);
        do { Bits b; b.i=i&~4095; t_h=b.f; } while(0);
        t_l=r-((t_h-3.0f)-s2);
        u=s_h*t_h;
        v=s_l*t_h+t_l*s;
        p_h=u+v;
        do { Bits b; b.f=p_h; i=b.i; } while(0);
        do { Bits b; b.i=i&~4095; p_h=b.f; } while(0);
        p_l=v-(p_h-u);
        z_h=cph*p_h;
        z_l=cpl*p_h+p_l*cp+D_003bcdd0[k];
        t=(float)n;
        t1=((z_h+z_l)+D_003bcdc8[k])+t;
        do { Bits b; b.f=t1; i=b.i; } while(0);
        do { Bits b; b.i=i&~4095; t1=b.f; } while(0);
        t2=z_l-(((t1-t)-D_003bcdc8[k])-z_h);
    }
    s=one;
    if(((((unsigned)hx>>31)-1)|(yisint-1))==0) s=-one;
    y1=y;
    do { Bits b; b.f=y1; i=b.i; } while(0);
    do { Bits b; b.i=i&~4095; y1=b.f; } while(0);
    p_l=(y-y1)*t1+y*t2;
    p_h=y1*t1;
    z=p_l+p_h;
    do { Bits b; b.f=z; j=b.i; } while(0);
    i=j&0x7fffffff;
    if(j>0) {
        if(i>0x43010000) return s*huge*huge;
        if(i==0x43010000 && p_l+0x1.715476p-25f>z-p_h) return s*huge*huge;
    } else {
        if(i>0x42fc0000) return s*tiny*tiny;
        if(i==0x42fc0000 && p_l<=z-p_h) return s*tiny*tiny;
    }
    k=(i>>23)-127;
    n=0;
    if(i>0x3f000000) {
        n=j+(0x800000>>(k+1));
        k=(((unsigned)n>>23)&255)-127;
        do { Bits b; b.i=n&~(0x007fffff>>k); t=b.f; } while(0);
        n=((n&0x7fffff)|0x800000)>>(23-k);
        if(j<0) n=-n;
        p_h-=t;
    }
    t=p_l+p_h;
    do { Bits b; b.f=t; i=b.i; } while(0);
    do { Bits b; b.i=i&~4095; t=b.f; } while(0);
    u=t*loghi;
    v=(p_l-(t-p_h))*log2+t*loglo;
    z=u+v;
    w=v-(z-u);
    t=z*z;
    t1=z-t*(p1+t*(p2+t*(p3+t*(p4+t*p5))));
    r=(z*t1)/(t1-two)-(w+z*w);
    z=one-(r-z);
    do { Bits b; b.f=z; j=b.i; } while(0);
    j+=(unsigned)n<<23;
    if((j>>23)<=0) z=scalbnf(z,n);
    else { do { Bits b; b.i=j; z=b.f; } while(0); }
    return s*z;
}
