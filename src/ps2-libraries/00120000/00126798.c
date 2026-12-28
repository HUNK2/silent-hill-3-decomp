/* SH3_RODATA 0x003bcd38 */
/* Double pi/2 reduction. Constants recovered from the stage-independent data.
 * For very large inputs the mantissa is broken into base 2^24 digits. */
typedef union { double d; unsigned long long bits; struct { unsigned lo; int hi; } w; } Double;
extern const int D_003bcc68[],D_003bcb60[];
extern double fabs(double);
extern int __kernel_rem_pio2(double *,double *,int,int,int,const int *);
int __ieee754_rem_pio2(double x,double *y)
{
    const double inv=0x1.45f306dc9c883p-1,
        a=0x1.921fb54400000p0,at=0x1.0b4611a626331p-34,
        b=0x1.0b4611a600000p-34,bt=0x1.3198a2e037072p-69,
        c=0x1.3198a2e000000p-69,ct=0x1.b839a252049c0p-104;
    double z,w,t,r,fn,tx[3];
    int e0,i,j,nx,n,ix,hx;
    do { Double u; u.d=x; hx=u.w.hi; } while(0);
    ix=hx&0x7fffffff;
    if(ix<=0x3fe921fb){y[0]=x;y[1]=0;return 0;}
    if(ix<0x4002d97c){
        if(hx>0){
            z=x-a;
            if(ix!=0x3ff921fb){
                y[0]=z-at;
                y[1]=(z-y[0])-at;
            }else{
                z-=b;
                y[0]=z-bt;
                y[1]=(z-y[0])-bt;
            }
            return 1;
        }else{
            z=x+a;
            if(ix!=0x3ff921fb){
                y[0]=z+at;
                y[1]=(z-y[0])+at;
            }else{
                z+=b;
                y[0]=z+bt;
                y[1]=(z-y[0])+bt;
            }
            return -1;
        }
    }
    if(ix<=0x413921fb){
        t=fabs(x);
        n=(int)(t*inv+0.5);
        fn=(double)n;
        r=t-fn*a;
        w=fn*at;
        if(n<32 && ix!=D_003bcc68[n-1]) y[0]=r-w;
        else{
            j=ix>>20;
            y[0]=r-w;
            do { Double u; u.d=y[0]; i=j-((int)(u.bits>>52)&0x7ff); } while(0);
            if(i>16){
                t=r;
                w=fn*b;
                r=t-w;
                w=fn*bt-((t-r)-w);
                y[0]=r-w;
                do { Double u; u.d=y[0]; i=j-((int)(u.bits>>52)&0x7ff); } while(0);
                if(i>49){
                    t=r;
                    w=fn*c;
                    r=t-w;
                    w=fn*ct-((t-r)-w);
                    y[0]=r-w;
                }
            }
        }
        y[1]=(r-y[0])-w;
        if(hx<0){y[0]=-y[0];y[1]=-y[1];return -n;}
        return n;
    }
    if(ix>=0x7ff00000){y[0]=y[1]=x-x;return 0;}
    { unsigned low;
    do { Double u; u.d=x; low=u.w.lo; } while(0);
    z=0.0;
    do { Double u; u.d=z; u.w.lo=low; z=u.d; } while(0);
    }
    e0=(ix>>20)-1046;
    do { Double u; u.d=z; u.w.hi=ix-(e0<<20); z=u.d; } while(0);
    for(i=0;i<2;i++){
        tx[i]=(double)(int)z;
        z=(z-tx[i])*16777216.0;
    }
    tx[2]=z;
    nx=3;
    while(tx[nx-1]==0.0) nx--;
    n=__kernel_rem_pio2(tx,y,e0,nx,2,D_003bcb60);
    if(hx<0){y[0]=-y[0];y[1]=-y[1];return -n;}
    return n;
}
