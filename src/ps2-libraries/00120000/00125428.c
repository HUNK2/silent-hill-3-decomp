/* Inferred double remainder. EE signed shifts are used for the leading-bit scan. */
typedef union {double d; struct {unsigned lo; int hi;} w;} Bits;
extern const double D_003bc980[2];
double __ieee754_fmod(double x,double y)
{
    int n,hx,hy,hz,ix,iy,sx,i;
    unsigned lx,ly,lz;
    do { Bits u; u.d=x; hx=u.w.hi; lx=u.w.lo; } while(0);
    do { Bits u; u.d=y; hy=u.w.hi; ly=u.w.lo; } while(0);
    sx=hx&0x80000000;
    hx^=sx;
    hy&=0x7fffffff;
    if((hy|ly)==0 || hx>=0x7ff00000 || (hy|((ly|-ly)>>31))>0x7ff00000)
        return (x*y)/(x*y);
    if(hx<=hy) {
        if(hx<hy || lx<ly) return x;
        if(lx==ly) return D_003bc980[(unsigned)sx>>31];
    }
    if(hx<0x100000) {
        if(!hx) for(ix=-1043,i=lx;i>0;i<<=1) ix--;
        else for(ix=-1022,i=hx<<11;i>0;i<<=1) ix--;
    } else ix=(hx>>20)-1023;
    if(hy<0x100000) {
        if(!hy) for(iy=-1043,i=ly;i>0;i<<=1) iy--;
        else for(iy=-1022,i=hy<<11;i>0;i<<=1) iy--;
    } else iy=(hy>>20)-1023;
    if(ix>=-1022) hx=0x100000|(hx&0xfffff);
    else {
        n=-1022-ix;
        if(n<=31){hx=(hx<<n)|(lx>>(32-n));lx<<=n;}
        else {hx=lx<<(n-32);lx=0;}
    }
    if(iy>=-1022) hy=0x100000|(hy&0xfffff);
    else {
        n=-1022-iy;
        if(n<=31){hy=(hy<<n)|(ly>>(32-n));ly<<=n;}
        else {hy=ly<<(n-32);ly=0;}
    }
    n=ix-iy;
    while(n--) {
        hz=hx-hy;
        lz=lx-ly;
        if(lx<ly) hz--;
        if(hz<0){hx=hx+hx+(lx>>31);lx+=lx;}
        else {
            if(!(hz|lz)) return D_003bc980[(unsigned)sx>>31];
            hx=hz+hz+(lz>>31);lx=lz+lz;
        }
    }
    hz=hx-hy; lz=lx-ly;
    if(lx<ly) hz--;
    if(hz>=0){hx=hz;lx=lz;}
    if(!(hx|lx)) return D_003bc980[(unsigned)sx>>31];
    while(hx<0x100000){hx=hx+hx+(lx>>31);lx+=lx;iy--;}
    if(iy>=-1022){
        hx=(hx-0x100000)|((iy+1023)<<20);
        do { Bits out; out.w.hi=hx|sx; out.w.lo=lx; x=out.d; } while(0);
    } else {
        n=-1022-iy;
        if(n<=20){lx=(lx>>n)|((unsigned)hx<<(32-n));hx>>=n;}
        else if(n<=31){lx=(hx<<(32-n))|(lx>>n);hx=sx;}
        else {lx=hx>>(n-32);hx=sx;}
        do { Bits out; out.w.hi=hx|sx; out.w.lo=lx; x=out.d; } while(0);
    }
    return x;
}
